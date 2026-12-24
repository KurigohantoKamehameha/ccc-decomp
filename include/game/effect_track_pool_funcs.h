#ifndef GAME_EFFECT_TRACK_POOL_FUNCS_H
#define GAME_EFFECT_TRACK_POOL_FUNCS_H

typedef struct EffectTrack EffectTrack;

#ifdef __cplusplus
extern "C" {
#endif
int EffectTrackPool_Free(int p0);
void EffectTrackPool_FreeIndex(int i);
int EffectTrackPool_Get(int arg0);
int EffectTrackPool_Init(int a, int b);
char *EffectTrackPool_InitList(char *base, int n, int arg2, int arg3);
int EffectTrackPool_New(int a, int b);
EffectTrack *EffectTrackPool_Take(void);
#ifdef __cplusplus
}
#endif

#endif
