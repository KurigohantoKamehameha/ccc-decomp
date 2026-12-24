#ifndef GAME_MEM_FUNCS_H
#define GAME_MEM_FUNCS_H

extern "C" {
void Mem_Free(void *);
void Mem_FreeHeap3(void *p);
void Mem_InitHeaps(void);
void Mem_InitHeapsStub(void);
void *Mem_New(unsigned int);
void *Mem_NewArray(unsigned int size);
void *Mem_NewFromHeap(int heap, unsigned int size, int align);
}

#endif
