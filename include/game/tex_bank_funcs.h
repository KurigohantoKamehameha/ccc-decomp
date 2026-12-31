#ifndef GAME_TEX_BANK_FUNCS_H
#define GAME_TEX_BANK_FUNCS_H

#include "game/addr.h"

typedef struct TexBankEntry TexBankEntry;
typedef struct TexRef TexRef;
typedef struct Texture Texture;

#ifdef __cplusplus
extern "C" {
#endif
Texture *TexBank_CreateResource(Texture *src);
void TexBank_DeleteResource(Texture *texture);
void TexBank_Destroy(TexBankEntry *entry);
void TexBank_DestroyStub(void);
TexBankEntry *TexBank_FindFree(int *out);
void TexBank_Free(int id);
TexBankEntry *TexBank_Get(int id);
TexRef *TexBank_GetImage(int handle);
Addr TexBank_GetResourceSize(Texture *texture);
unsigned int TexBank_Load(char *name, int id, unsigned int flags);
void *TexBank_New(int id, int count);
void TexBank_SetSlot(int id, int slot);
void TexBank_SetUseEdram(unsigned char useEdram);
#ifdef __cplusplus
}
#endif

#endif
