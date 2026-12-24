#ifndef GAME_FILE_TASK_FUNCS_H
#define GAME_FILE_TASK_FUNCS_H

typedef struct FileTask FileTask;

#ifdef __cplusplus
extern "C" {
#endif
int FileTask_Cancel(FileTask *fileTask);
void FileTask_CloseLoader(void);
void *FileTask_Find(int arg0);
FileTask *FileTask_FindByBaseName(const char *name);
void FileTask_InitQueue(void);
void FileTask_Remove(FileTask *fileTask);
void FileTask_Update(void);
#ifdef __cplusplus
}
#endif

#endif
