#ifndef GAME_EFFECT_HEAP_FUNCS_H
#define GAME_EFFECT_HEAP_FUNCS_H

#ifdef __cplusplus
extern "C" {
#endif
void EffectHeap_Free(void *ap);
void EffectHeap_Init(char *buf, int size);
void *EffectHeap_New(unsigned int n);
#ifdef __cplusplus
}
#endif

#endif
