#ifndef GAME_EFFECT_HEAP_FUNCS_H
#define GAME_EFFECT_HEAP_FUNCS_H

#ifdef __cplusplus
extern "C" {
#endif
void EffectHeap_Free(void *ptr);
void EffectHeap_Init(char *buffer, int size);
void *EffectHeap_New(unsigned int requestedSize);
#ifdef __cplusplus
}
#endif

#endif
