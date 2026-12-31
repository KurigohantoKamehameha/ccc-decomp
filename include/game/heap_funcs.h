#ifndef GAME_HEAP_FUNCS_H
#define GAME_HEAP_FUNCS_H

#include "game/addr.h"

// The original passes __FILE__ of its own header, so the path is part of the game data
#define HEAP_FILE "p:/Game2/Fate/Fate//IePSPlib/System/IePSPMemory.h"

enum HeapId {
    HEAP_SOUND = 0,
    HEAP_NEW_WORK = 1,
    HEAP_SYSTEM = 2,
    HEAP_GAME = 3,
    HEAP_MASTER = 4,
    HEAP_SERVANT = 5,
    HEAP_CRI = 6
};

#ifdef __cplusplus
extern "C" {
#endif
void Heap_Create(void *heap, const char *name, int size, int unused);
void Heap_FreeOrFail(void *heap, void *ptr);
void *Heap_Get(int index);
int Heap_GetFreeSize(void *heap);
void Heap_InitAll(int sysSize, int gameSize, int soundSize, int masterSize, int servantSize, int newWorkSize, int criSize, int arg7);
void Heap_InitBlock(Addr block, Addr heap, Addr name, int size, int arg4);
void *Heap_NewOrFail(void *heap, Addr size, int x, int align, const char *file, int line);
void *Heap_NewTaggedOrFail(void *heap, UAddr size, int x, int align, const char *file, int line);
#ifdef __cplusplus
}
#endif

#endif
