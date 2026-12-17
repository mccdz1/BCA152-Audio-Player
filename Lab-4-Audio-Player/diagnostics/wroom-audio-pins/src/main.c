// Standalone GPIO activity check for WROOM. The MAX98357A does not send feedback.
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "driver/gpio.h"
#include "driver/i2s_std.h"
#include "driver/pulse_cnt.h"
#include "esp_timer.h"
#include "esp_log.h"
#include "player.h"
#include "pins.h"

extern const int16_t sounds[] asm("_binary_sounds_bin_start");
static const int pins[]={AUDIO_BCLK,AUDIO_WS,AUDIO_DATA};
static const char *names[]={"Dog","Donkey","Goose","Sheep"};
static pcnt_unit_handle_t units[3];

static void connect_counters(void) {
    for (int i=0;i<3;i++) {
        pcnt_unit_config_t u={.low_limit=-32767,.high_limit=32767};
        pcnt_chan_config_t c={.edge_gpio_num=pins[i],.level_gpio_num=-1};
        pcnt_channel_handle_t ch;
        ESP_ERROR_CHECK(pcnt_new_unit(&u,&units[i]));
        ESP_ERROR_CHECK(pcnt_new_channel(units[i],&c,&ch));
        ESP_ERROR_CHECK(pcnt_channel_set_edge_action(ch,PCNT_CHANNEL_EDGE_ACTION_INCREASE,
                                                       PCNT_CHANNEL_EDGE_ACTION_HOLD));
        ESP_ERROR_CHECK(pcnt_channel_set_level_action(ch,PCNT_CHANNEL_LEVEL_ACTION_KEEP,
                                                       PCNT_CHANNEL_LEVEL_ACTION_KEEP));
        ESP_ERROR_CHECK(pcnt_unit_enable(units[i]));
    }
}

static void write_block(i2s_chan_handle_t tx, Player *p) {
    int16_t out[BLOCK*2];
    render_audio(p,sounds,out);
    size_t n=0;
    ESP_ERROR_CHECK(i2s_channel_write(tx,out,sizeof out,&n,1000));
    ESP_ERROR_CHECK(n==sizeof out?ESP_OK:ESP_FAIL);
}

static bool check(i2s_chan_handle_t tx,int idx,bool muted) {
    Player p={.track=idx,.volume=2,.playing=true,.muted=muted};
    const int blocks=muted?39:FRAMES/BLOCK;
    int64_t dt=0,edges[3]={0};
    for(int b=0;b<9;b++) write_block(tx,&p);
    // Three blocks take about 30 ms. A 16-bit counter cannot wrap at 512 kHz in that time.
    for(int b=9;b+3<=blocks;b+=3) {
        for(int i=0;i<3;i++) ESP_ERROR_CHECK(pcnt_unit_clear_count(units[i]));
        int64_t start=esp_timer_get_time();
        for(int i=0;i<3;i++) ESP_ERROR_CHECK(pcnt_unit_start(units[i]));
        for(int k=0;k<3;k++) write_block(tx,&p);
        for(int i=0;i<3;i++) ESP_ERROR_CHECK(pcnt_unit_stop(units[i]));
        int64_t elapsed=esp_timer_get_time()-start;
        if(elapsed<15000 || elapsed>55000) continue;
        dt+=elapsed;
        for(int i=0;i<3;i++) {
            int count=0;
            ESP_ERROR_CHECK(pcnt_unit_get_count(units[i],&count));
            edges[i]+=count;
        }
    }
    const int bclk=dt?(int)(edges[0]*1000000/dt):0;
    const int ws=dt?(int)(edges[1]*1000000/dt):0;
    bool ok=dt>(muted?200000:2500000) && bclk>501760 && bclk<522240 &&
            ws>15680 && ws<16320 && (muted?edges[2]==0:edges[2]>100);
    ESP_LOGI("Lab4","%s %s | BCLK %d Hz LRC %d Hz DATA %d rising edges in %d ms",
             muted?"Mute":names[idx],ok?"PASS":"CHECK",bclk,ws,(int)edges[2],(int)(dt/1000));
    return ok;
}

void app_main(void) {
    i2s_chan_handle_t tx;
    i2s_chan_config_t cfg=I2S_CHANNEL_DEFAULT_CONFIG(I2S_NUM_AUTO,I2S_ROLE_MASTER);
    cfg.dma_desc_num=4;
    cfg.dma_frame_num=BLOCK;
    ESP_ERROR_CHECK(i2s_new_channel(&cfg,&tx,NULL));
    i2s_std_config_t audio={
        .clk_cfg=I2S_STD_CLK_DEFAULT_CONFIG(RATE),
        .slot_cfg=I2S_STD_PHILIPS_SLOT_DEFAULT_CONFIG(I2S_DATA_BIT_WIDTH_16BIT,I2S_SLOT_MODE_STEREO),
        .gpio_cfg={.mclk=I2S_GPIO_UNUSED,.bclk=AUDIO_BCLK,.ws=AUDIO_WS,.dout=AUDIO_DATA,.din=I2S_GPIO_UNUSED}};
    ESP_ERROR_CHECK(i2s_channel_init_std_mode(tx,&audio));
    ESP_ERROR_CHECK(i2s_channel_enable(tx));
    connect_counters();
    ESP_LOGI("Lab4","WROOM pin check BCLK %d, LRC %d, DATA %d",pins[0],pins[1],pins[2]);
    bool pass=check(tx,0,true);
    for(int t=0;t<TRACKS;t++) pass &= check(tx,t,false);
    pass &= check(tx,1,true);
    ESP_ERROR_CHECK(i2s_channel_disable(tx));
    ESP_LOGI("Lab4","GPIO activity %s. Amp output unmeasured.",pass?"PASS":"CHECK");
}
