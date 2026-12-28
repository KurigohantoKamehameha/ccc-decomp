#ifndef GAME_EMITTER_POOL_FUNCS_H
#define GAME_EMITTER_POOL_FUNCS_H

typedef struct Emitter Emitter;
typedef struct EmitterEntry EmitterEntry;

#ifdef __cplusplus
extern "C" {
#endif
void EmitterPool_Free(int index);
void EmitterPool_FreeEmitter(Emitter *emitter);
void EmitterPool_FreeIndex(int index);
void EmitterPool_FreeIndexStub(short arg0);
int EmitterPool_Get(int index);
int EmitterPool_GetParent(short index);
int EmitterPool_Init(int base, int capacity);
char *EmitterPool_InitList(char *base, int capacity);
int EmitterPool_New(int base, EmitterEntry *emitterEntry, short parentEmitter, unsigned char index, int flag);
#ifdef __cplusplus
}
#endif

#endif
