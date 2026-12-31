#ifndef GAME_HEAP3_FUNCS_H
#define GAME_HEAP3_FUNCS_H

#include "game/addr.h"

#ifdef __cplusplus
extern "C" {
#endif
void Heap3_Delete(void *ptr);
void *Heap3_NewArrayTagged(Addr size, int tagged);
void *Heap3_NewTagged(int size, int tagged);
#ifdef __cplusplus
}
#endif

#endif
