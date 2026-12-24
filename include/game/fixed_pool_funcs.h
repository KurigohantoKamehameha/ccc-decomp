#ifndef GAME_FIXED_POOL_FUNCS_H
#define GAME_FIXED_POOL_FUNCS_H

struct FileTask;
struct Pool;

extern "C" {
void FixedPool_Delete(void *p);
Pool *FixedPool_New(int elem_size, int count);
void FixedPool_Return(char *a, FileTask *fileTask);
void *FixedPool_Take(void *pArg);
}

#endif
