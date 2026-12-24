#ifndef GAME_PACK_FILE_FUNCS_H
#define GAME_PACK_FILE_FUNCS_H

typedef struct ObjFilePack ObjFilePack;
typedef struct ResTableEntry ResTableEntry;

#ifdef __cplusplus
extern "C" {
#endif
unsigned int PackFile_GetCount(ObjFilePack *objFilePack);
char *PackFile_GetData(ObjFilePack *objFilePack, int i);
char *PackFile_GetName(ObjFilePack *objFilePack, int i);
unsigned int PackFile_GetSize(ObjFilePack *objFilePack, int i);
unsigned int *PackFile_GetSizes(ResTableEntry *resTableEntry);
int PackFile_HasNames(unsigned int **pp);
void *PackFile_Load(const char *a, int b, void *c, int d, void *e, int f, unsigned char tmp);
#ifdef __cplusplus
}
#endif

#endif
