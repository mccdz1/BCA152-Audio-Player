#include <assert.h>
#include <stdio.h>
#include "player.h"
static Controls c;
static Player p={.volume=2};
static int now;
static void press(int key) {
    poll_keys(&c,&p,key,now);
    poll_keys(&c,&p,key,now+25);
    poll_keys(&c,&p,0,now+55);
    poll_keys(&c,&p,0,now+80);
    now+=100;
}
static void center(void) { press(2); now+=310; poll_keys(&c,&p,0,now); }
int main(void) {
    static int16_t pcm[TRACKS*FRAMES], out[2*BLOCK];
    FILE *f=fopen("src/sounds.bin","rb");
    assert(f && fread(pcm,1,sizeof pcm,f)==sizeof pcm && fgetc(f)==EOF);
    fclose(f);
    for (int i=0;i<TRACKS;i++) {
        assert(p.track==i);
        center();
        assert(p.playing);
        bool audible=false;
        for (int j=0;j<FRAMES/BLOCK;j++) {
            assert(render_audio(&p,pcm,out)==(j==FRAMES/BLOCK-1));
            for(int k=0;k<BLOCK;k++) {
                audible |= out[k*2]!=0;
                assert(out[k*2]==out[k*2+1]);
            }
        }
        assert(audible && !p.playing && !p.position);
        press(4);
    }
    assert(!p.track);
    press(1); assert(p.track==3);
    center(); render_audio(&p,pcm,out); center();
    render_audio(&p,pcm,out); assert(!p.playing && p.position==BLOCK);
    press(2); press(2); assert(p.mixer && !p.playing);
    for(int i=0;i<15;i++) press(1);
    assert(p.volume==0);
    for(int i=0;i<15;i++) press(4);
    assert(p.volume==10);
    center(); assert(p.muted);
    press(2); press(2); center(); assert(!p.mixer && p.playing);
    for(int j=0;j<50;j++) {
        render_audio(&p,pcm,out);
        for(int k=0;k<BLOCK*2;k++) assert(out[k]==0);
    }
    press(2); press(2); center(); assert(!p.muted && p.playing);
    puts("PASS: four clips, stereo, auto-stop, wrap, pause/resume, mode, volume and mute");
}
