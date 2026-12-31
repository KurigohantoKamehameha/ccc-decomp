#ifndef GAME_FILE_TASK_FUNCS_H
#define GAME_FILE_TASK_FUNCS_H

#include "game/addr.h"

typedef struct FileTask FileTask;

#ifdef __cplusplus
extern "C" {
#endif
int FileTask_Cancel(FileTask *fileTask);
void FileTask_CloseLoader(void);
void *FileTask_Find(Addr name);
FileTask *FileTask_FindByBaseName(const char *name);
void FileTask_InitQueue(void);
void FileTask_Remove(FileTask *fileTask);
void FileTask_Update(void);
#ifdef __cplusplus
}
#endif

#endif
