#ifndef GAME_EFFECT_TRACK_POOL_FUNCS_H
#define GAME_EFFECT_TRACK_POOL_FUNCS_H

struct EffectTrack;

extern "C" {
int EffectTrackPool_Free(int p0);
void EffectTrackPool_FreeIndex(int i);
int EffectTrackPool_Get(int arg0);
int EffectTrackPool_Init(int a, int b, int c, int d);
char *EffectTrackPool_InitList(char *base, int n, int arg2, int arg3);
int EffectTrackPool_New(int a, int b);
EffectTrack *EffectTrackPool_Take(void);
}

#endif
