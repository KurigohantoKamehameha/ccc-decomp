#ifndef GAME_EMITTER_POOL_FUNCS_H
#define GAME_EMITTER_POOL_FUNCS_H

struct Emitter;
struct EmitterEntry;

extern "C" {
int EmitterPool_Free(int p0);
void EmitterPool_FreeEmitter(Emitter *p0);
void EmitterPool_FreeIndex(int i);
void EmitterPool_FreeIndexStub(short arg0);
int EmitterPool_Get(int arg0);
int EmitterPool_GetParent(short param_1);
int EmitterPool_Init(int a, int b, int c, int d);
char *EmitterPool_InitList(char *base, int n, int arg2, int arg3);
int EmitterPool_New(int a, EmitterEntry *emitterEntry, short c, unsigned char d, int e);
}

#endif
