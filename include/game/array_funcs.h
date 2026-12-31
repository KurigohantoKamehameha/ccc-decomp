#ifndef GAME_ARRAY_FUNCS_H
#define GAME_ARRAY_FUNCS_H

#include "game/addr.h"

// Array new and delete of the C++ runtime. A null array is taken from the heap; a count of -1 reads it from the array.
#ifdef __cplusplus
extern "C" {
#endif
void *__vec_new(void *array, int count, int size, void *constructor);
void __vec_delete(void *array, int count, int size, void *destructor, int freeArray, int unused);
// Constructs an array in memory the caller has.
void *func_0898854C(void *array, int count, int size, void *constructor, void *destructor);
#ifdef __cplusplus
}
#endif

#endif
