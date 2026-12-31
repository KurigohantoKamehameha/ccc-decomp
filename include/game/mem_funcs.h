#ifndef GAME_MEM_FUNCS_H
#define GAME_MEM_FUNCS_H

// For a file's own global `new`, which some compilers do not allow to be private (port/compat/compat.h).
#ifndef GLOBAL_INLINE
#define GLOBAL_INLINE inline
#endif

#ifdef __cplusplus
extern "C" {
#endif
void Mem_Free(void *ptr);
void Mem_FreeHeap3(void *ptr);
void Mem_InitHeaps(void);
void Mem_InitHeapsStub(void);
void *Mem_New(unsigned int size);
void *Mem_NewArray(unsigned int size);
void *Mem_NewFromHeap(int heap, unsigned int size, int align);
#ifdef __cplusplus
}
#endif

#endif
