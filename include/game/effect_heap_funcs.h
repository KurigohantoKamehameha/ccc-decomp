#ifndef GAME_EFFECT_HEAP_FUNCS_H
#define GAME_EFFECT_HEAP_FUNCS_H

extern "C" {
void EffectHeap_Free(void *ap);
void EffectHeap_Init(char *buf, int size);
void *EffectHeap_New(unsigned int n);
}

#endif
