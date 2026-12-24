#ifndef GAME_OBJ_FILE_FUNCS_H
#define GAME_OBJ_FILE_FUNCS_H

typedef struct ObjFileEntry ObjFileEntry;

#ifdef __cplusplus
extern "C" {
#endif
ObjFileEntry *ObjFile_CreateBufferEntry(const char *name, int mode, unsigned int flags, int heap, int owner);
ObjFileEntry *ObjFile_CreateEntry(const char *name, int mode, unsigned int flags, int heap, int owner);
ObjFileEntry *ObjFile_CreatePackEntry(const char *name, void *data, unsigned int flags, int size, int heap, void *(*create)(int, int), void (*release)(void *));
void *ObjFile_FindDataByName(const char *name, int ref, int *size);
void *ObjFile_FindEntry(const char *s);
int ObjFile_FindValueByKey(int key);
void ObjFile_FreeBuffers(ObjFileEntry *objFileEntry);
void ObjFile_InitGlobal(void);
int ObjFile_ReleaseByFlags(int mask, int skip);
int ObjFile_ReleaseFlag10(void);
ObjFileEntry *ObjFile_ResetPackRefs(ObjFileEntry *objFileEntry, int u, void *data, unsigned int flags, int size, int heap, void *(*create)(int, int), void (*release)(void *));
#ifdef __cplusplus
}
#endif

#endif
