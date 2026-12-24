#ifndef GAME_TEX_REF_FUNCS_H
#define GAME_TEX_REF_FUNCS_H

struct TexRef;
struct Texture;

extern "C" {
void TexRef_BindImage(TexRef *texRef, int arg1);
TexRef *TexRef_Ctor(TexRef *texRef);
void TexRef_Dtor(void *p, int flag);
int TexRef_GetClutBlocks(TexRef *texRef);
int TexRef_GetClutCmdCount(TexRef *texRef);
int TexRef_GetClutSize(TexRef *texRef);
Texture *TexRef_GetTexture(TexRef *texRef);
void TexRef_QueueClut(TexRef *texRef);
void TexRef_QueueImage(TexRef *texRef, int arg1);
void TexRef_SetTexture(TexRef *texRef, void *tArg);
unsigned int *TexRef_WriteClutCmds(TexRef *texRef, unsigned int *c);
unsigned int *TexRef_WriteImageCmds(TexRef *texRef, unsigned int *p);
}

#endif
