#ifndef GAME_PACK_FILE_FUNCS_H
#define GAME_PACK_FILE_FUNCS_H

#include "game/ref.h"
#include "game/addr.h"

typedef struct ObjFilePack ObjFilePack;
typedef struct ResTableEntry ResTableEntry;

#ifdef __cplusplus
extern "C" {
#endif
unsigned int PackFile_GetCount(ObjFilePack *objFilePack);
char *PackFile_GetData(ObjFilePack *objFilePack, int index);
char *PackFile_GetName(ObjFilePack *objFilePack, int index);
unsigned int PackFile_GetSize(ObjFilePack *objFilePack, int index);
unsigned int *PackFile_GetSizes(ResTableEntry *resTableEntry);
int PackFile_HasNames(REF(unsigned int) *pp);
void *PackFile_Load(const char *path, int flags, void *outSize, int heap, void *create, Addr release, unsigned char tmp);
#ifdef __cplusplus
}
#endif

#endif
