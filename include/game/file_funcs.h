#ifndef GAME_FILE_FUNCS_H
#define GAME_FILE_FUNCS_H

#include "game/addr.h"

// The other bits only group files for ObjFile_ReleaseByFlags.
enum FileFlag {
    FILE_IS_PACK = 0x1,
    FILE_PRELOAD = 0x2,
    FILE_AT_HEAP_END = 0x4,
    FILE_COMPRESSED = 0x10,
    FILE_EXACT_NAME = 0x40,
    FILE_ADD_PAK_EXT = 0x80,
    FILE_CUSTOM_MEMORY = 0x20000
};

enum CriLoaderStatus {
    CRI_LOADER_STOPPED = 0,
    CRI_LOADER_COMPLETE = 2,
    CRI_LOADER_ERROR = 3
};

typedef struct FileBuffer FileBuffer;

#ifdef __cplusplus
extern "C" {
#endif
void File_DecodeText(int format, int a, int b);
int File_Free(void *ptr);
void File_FreeBuffer(FileBuffer *fileBuffer, void *ptr);
int File_GetReadSize(Addr loader);
void *File_Load(const char *name, int flags, int *outSize, int heap, void *(*create)(int, int), void (*release)(void *));
void *File_LoadDirect(const char *path, int flags, int *outSize, int heap, void *(*get)(unsigned int, int), void *put);
void File_NewBuffer(FileBuffer *fileBuffer, unsigned int size);
int File_PickHeap(int heap, Addr path);
int File_ReadAsync(Addr fd, const char *name, Addr buffer, int offset, unsigned int size, int wait);
void File_SetHeapPicker(void *picker);
void File_WaitClose(Addr loader);
#ifdef __cplusplus
}
#endif

#endif
