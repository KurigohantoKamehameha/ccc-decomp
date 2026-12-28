#ifndef GAME_FIXED_POOL_FUNCS_H
#define GAME_FIXED_POOL_FUNCS_H

typedef struct FileTask FileTask;
typedef struct FixedPool FixedPool;

#ifdef __cplusplus
extern "C" {
#endif
void FixedPool_Delete(void *pool);
FixedPool *FixedPool_New(int elem_size, int count);
void FixedPool_Return(char *pool, FileTask *fileTask);
void *FixedPool_Take(void *pool);
#ifdef __cplusplus
}
#endif

#endif
