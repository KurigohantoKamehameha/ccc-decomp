#ifndef GAME_FILE_FUNCS_H
#define GAME_FILE_FUNCS_H

typedef struct FileBuffer FileBuffer;

#ifdef __cplusplus
extern "C" {
#endif
void File_DecodeText(void);
int File_Free(void *ptr);
void File_FreeBuffer(FileBuffer *fileBuffer, void *p);
int File_GetReadSize(int x);
void *File_Load(const char *name, int flags, int *outSize, int heap, void *(*create)(int, int), void (*release)(void *));
void *File_LoadDirect(const char *path, int flags, int *out, int heap, void *(*get)(unsigned int, int), void *put);
void *File_NewBuffer(FileBuffer *fileBuffer, unsigned int size);
int File_PickHeap(int a, int b);
int File_ReadAsync(int fd, const char *name, int c, int d, unsigned int e, int wait);
void File_SetHeapPicker(void *f);
void File_WaitClose(int x);
#ifdef __cplusplus
}
#endif

#endif
