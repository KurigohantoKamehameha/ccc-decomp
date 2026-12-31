#ifndef GAME_EFFECT_TRACK_POOL_FUNCS_H
#define GAME_EFFECT_TRACK_POOL_FUNCS_H

#include "game/addr.h"

typedef struct EffectTrack EffectTrack;

#ifdef __cplusplus
extern "C" {
#endif
void EffectTrackPool_Free(int index);
void EffectTrackPool_FreeIndex(int index);
Addr EffectTrackPool_Get(int index);
Addr EffectTrackPool_Init(Addr base, int capacity);
char *EffectTrackPool_InitList(char *base, int capacity);
int EffectTrackPool_New(Addr data, Addr entry);
EffectTrack *EffectTrackPool_Take(void);
#ifdef __cplusplus
}
#endif

#endif
