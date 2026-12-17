#pragma once
#include <stdbool.h>
#include <stdint.h>

enum { TRACKS=4, RATE=16000, FRAMES=RATE*3, BLOCK=160 };
typedef struct {
    int track, volume, position;
    bool playing, muted, mixer;
} Player;
typedef struct { bool stable, sample; int64_t changed; } Key;
typedef struct { Key keys[3]; int64_t deadline; } Controls;

static inline bool poll_keys(Controls *c, Player *p, unsigned mask, int64_t now) {
    bool redraw=false;
    if (c->deadline && now >= c->deadline) {
        c->deadline=0;
        if (p->mixer) p->muted=!p->muted;
        else p->playing=!p->playing;
        redraw=true;
    }
    for (int i=0; i<3; ++i) {
        Key *k=&c->keys[i];
        bool down=(mask>>i)&1;
        if (down!=k->sample) { k->sample=down; k->changed=now; }
        if (down==k->stable || now-k->changed<20) continue;
        k->stable=down;
        if (!down) continue;
        if (i==1) {
            if (!c->deadline) { c->deadline=now+300; continue; }
            c->deadline=0;
            p->mixer=!p->mixer;
        } else {
            int delta=i-1;
            if (p->mixer) {
                int v=p->volume+delta;
                p->volume=v<0?0:v>10?10:v;
            } else {
                p->track=(p->track+delta+TRACKS)%TRACKS;
                p->position=0;
                p->playing=false;
            }
        }
        redraw=true;
    }
    return redraw;
}

// Each source block is signed 16-bit mono. Duplicate it for either I2S slot.
static inline bool render_audio(Player *p, const int16_t *pcm, int16_t *stereo) {
    int gain=p->muted?0:p->volume;
    for (int i=0;i<BLOCK;i++) {
        int16_t x=0;
        if (p->playing) x=pcm[p->track*FRAMES+p->position++]*gain/10;
        stereo[2*i]=stereo[2*i+1]=x;
    }
    if (p->position<FRAMES) return false;
    p->position=0;
    p->playing=false;
    return true;
}
