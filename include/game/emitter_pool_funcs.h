#ifndef GAME_EMITTER_POOL_FUNCS_H
#define GAME_EMITTER_POOL_FUNCS_H

#include "game/addr.h"

typedef struct Emitter Emitter;
typedef struct EmitterEntry EmitterEntry;

#ifdef __cplusplus
extern "C" {
#endif
void EmitterPool_Free(int index);
void EmitterPool_FreeEmitter(Emitter *emitter);
void EmitterPool_FreeIndex(int index);
void EmitterPool_FreeIndexStub(short arg0);
Addr EmitterPool_Get(int index);
Addr EmitterPool_GetParent(short index);
Addr EmitterPool_Init(Addr base, int capacity);
char *EmitterPool_InitList(char *base, int capacity);
int EmitterPool_New(Addr base, EmitterEntry *emitterEntry, short parentEmitter, unsigned char index, int flag);
#ifdef __cplusplus
}
#endif

#endif
