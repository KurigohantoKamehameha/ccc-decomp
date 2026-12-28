#ifndef GAME_EFFECT_TRACK_POOL_FUNCS_H
#define GAME_EFFECT_TRACK_POOL_FUNCS_H

typedef struct EffectTrack EffectTrack;

#ifdef __cplusplus
extern "C" {
#endif
void EffectTrackPool_Free(int index);
void EffectTrackPool_FreeIndex(int index);
int EffectTrackPool_Get(int index);
int EffectTrackPool_Init(int base, int capacity);
char *EffectTrackPool_InitList(char *base, int capacity);
int EffectTrackPool_New(int data, int entry);
EffectTrack *EffectTrackPool_Take(void);
#ifdef __cplusplus
}
#endif

#endif
