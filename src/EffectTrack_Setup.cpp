#include "game/effect_track_funcs.h"

struct W {
    int data;
    unsigned short created : 1;
    unsigned short f1 : 1;
    unsigned short rest : 14;
    unsigned short startFrame;
};

void EffectTrack_Setup(EffectTrack *effectTrack, int base, unsigned short *p)
{
    ((W *)effectTrack)->startFrame = p[0];
    int o = 0;
    if (p[1])
        o = base + p[1];
    ((W *)effectTrack)->data = o;
    ((W *)effectTrack)->f1 = p[2] & 1;
}
