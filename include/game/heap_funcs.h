#ifndef GAME_HEAP_FUNCS_H
#define GAME_HEAP_FUNCS_H

#ifdef __cplusplus
extern "C" {
#endif
void Heap_Create(int a, int b, int c);
void Heap_FreeOrFail(void *h, void *p);
void *Heap_Get(int i);
int Heap_GetFreeSize(void *h);
void Heap_InitAll(int sysSize, int gameSize, int soundSize, int masterSize, int servantSize, int newWorkSize, int criSize, int arg7);
void Heap_InitBlock(int a, int b, int c, int d, int arg4);
void *Heap_NewOrFail(void *h, unsigned int size, int x, int align, const char *file, int line);
void *Heap_NewTaggedOrFail(void *h, unsigned int size, int x, int align, const char *file, int line);
#ifdef __cplusplus
}
#endif

#endif
