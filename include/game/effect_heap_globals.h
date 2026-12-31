#ifndef GAME_EFFECT_HEAP_GLOBALS_H
#define GAME_EFFECT_HEAP_GLOBALS_H

#include "game/ref.h"

typedef struct EffectHeapBlock EffectHeapBlock;

#ifdef __cplusplus
extern "C" {
#endif
extern REF(EffectHeapBlock) g_EffectHeap;
#ifdef __cplusplus
}
#endif

#endif
