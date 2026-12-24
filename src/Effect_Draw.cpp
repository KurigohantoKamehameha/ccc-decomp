#include "game/effect.h"

extern "C" {
int sceGuGetAllStatus(void);
void sceGuSetStatus(int, int);
void sceGuAlphaFunc(int, int, int);
void sceGuDepthMask(int);
void sceGuShadeModel(int);
void EffectRender_ResetState(void);
void Effect_UpdateFlags(Effect *);
void EffectContext_BeginDraw(Effect *);
void *EffectTrackPool_Get(int);
void EffectTrack_Draw(void *, Effect *);
void sceGuSetAllStatus(int);

void Effect_Draw(Effect *o)
{
    int ok = 1;
    if (o->drawCallback)
        ok = (*(int (**)(Effect *, int))&o->drawCallback)(o, o->drawArg);
    if (ok && (o->flags & 0x400) && o->trackCount) {
        int i = 0;
        int st = sceGuGetAllStatus();
        sceGuSetStatus(0, 1);
        sceGuAlphaFunc(7, 0, 0xFF);
        sceGuSetStatus(1, 1);
        sceGuSetStatus(2, 1);
        sceGuSetStatus(3, 0);
        sceGuSetStatus(4, 1);
        sceGuSetStatus(5, 0);
        sceGuSetStatus(6, 0);
        sceGuSetStatus(7, 0);
        sceGuSetStatus(9, 0);
        sceGuSetStatus(10, 0);
        sceGuSetStatus(11, 0);
        sceGuSetStatus(12, 0);
        sceGuSetStatus(13, 0);
        sceGuSetStatus(14, 0);
        sceGuSetStatus(21, 0);
        sceGuDepthMask(1);
        sceGuShadeModel(1);
        EffectRender_ResetState();
        Effect_UpdateFlags(o);
        EffectContext_BeginDraw(o);
        for (; i < o->trackCount; i++) {
            void *m = EffectTrackPool_Get(o->trackIds[i]);
            if (m)
                EffectTrack_Draw(m, o);
        }
        sceGuSetAllStatus(st);
    }
}
}
