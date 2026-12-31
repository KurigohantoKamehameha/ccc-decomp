#ifndef GAME_OBJ_FILE_FUNCS_H
#define GAME_OBJ_FILE_FUNCS_H

#include "game/addr.h"

typedef struct ObjFileEntry ObjFileEntry;

#ifdef __cplusplus
extern "C" {
#endif
ObjFileEntry *ObjFile_CreateBufferEntry(const char *name, Addr data, unsigned int flags, int size, int heap);
ObjFileEntry *ObjFile_CreateEntry(const char *name, Addr data, unsigned int flags, int size, int heap);
ObjFileEntry *ObjFile_CreatePackEntry(const char *name, void *data, unsigned int flags, int size, int heap, void *(*create)(int, int), void (*release)(void *));
void *ObjFile_FindDataByName(const char *name, int ref, int *size);
void *ObjFile_FindEntry(const char *name);
int ObjFile_FindValueByKey(Addr key);
void ObjFile_FreeBuffers(ObjFileEntry *objFileEntry);
void ObjFile_InitGlobal(void);
int ObjFile_ReleaseByFlags(int mask, int skip);
int ObjFile_ReleaseFlag10(void);
ObjFileEntry *ObjFile_ResetPackRefs(ObjFileEntry *objFileEntry, Addr u, void *data, unsigned int flags, int size, int heap, void *(*create)(int, int), void (*release)(void *));
#ifdef __cplusplus
}
#endif

#endif
