#ifndef GAME_EFFECT_HEAP_H
#define GAME_EFFECT_HEAP_H


typedef struct EffectHeapBlock {
    struct EffectHeapBlock *next;
    unsigned int size;
    unsigned int magic;
    int padC;
} EffectHeapBlock;

#endif
