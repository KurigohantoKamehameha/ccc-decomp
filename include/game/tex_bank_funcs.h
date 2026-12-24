#ifndef GAME_TEX_BANK_FUNCS_H
#define GAME_TEX_BANK_FUNCS_H

struct TexBankEntry;
struct TexRef;
struct Texture;

extern "C" {
Texture *TexBank_CreateResource(Texture *a0);
void TexBank_DeleteResource(Texture *o);
void TexBank_DestroyStub(void);
TexBankEntry *TexBank_FindFree(int *out);
void TexBank_Free(int x);
TexBankEntry *TexBank_Get(int id);
TexRef *TexBank_GetImage(int h);
int TexBank_GetResourceSize(Texture *p);
unsigned int TexBank_Load(char *param_1, int param_2, unsigned int param_3);
void *TexBank_New(int p0, int p1);
void TexBank_SetSlot(int i, int v);
void TexBank_SetUseEdram(unsigned char v);
}

#endif
