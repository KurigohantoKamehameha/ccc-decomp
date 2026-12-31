#ifndef GAME_EFFECT_HEAP_H
#define GAME_EFFECT_HEAP_H

#include "game/ref.h"


typedef struct EffectHeapBlock {
    REF(struct EffectHeapBlock) next;
    unsigned int size;
    unsigned int magic;
    int padC;
} EffectHeapBlock;

#endif
