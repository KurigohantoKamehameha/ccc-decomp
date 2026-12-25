#ifndef GAME_EMITTER_POOL_FUNCS_H
#define GAME_EMITTER_POOL_FUNCS_H

typedef struct Emitter Emitter;
typedef struct EmitterEntry EmitterEntry;

#ifdef __cplusplus
extern "C" {
#endif
void EmitterPool_Free(int p0);
void EmitterPool_FreeEmitter(Emitter *p0);
void EmitterPool_FreeIndex(int i);
void EmitterPool_FreeIndexStub(short arg0);
int EmitterPool_Get(int arg0);
int EmitterPool_GetParent(short param_1);
int EmitterPool_Init(int a, int b);
char *EmitterPool_InitList(char *base, int n);
int EmitterPool_New(int base, EmitterEntry *emitterEntry, short parentEmitter, unsigned char index, int flag);
#ifdef __cplusplus
}
#endif

#endif
