#ifndef GAME_TEX_REF_FUNCS_H
#define GAME_TEX_REF_FUNCS_H

typedef struct TexRef TexRef;
typedef struct Texture Texture;

#ifdef __cplusplus
extern "C" {
#endif
void TexRef_BindImage(TexRef *texRef, int arg1);
TexRef *TexRef_Ctor(TexRef *texRef);
void TexRef_Dtor(void *texRef, int flag);
int TexRef_GetClutBlocks(TexRef *texRef);
int TexRef_GetClutCmdCount(TexRef *texRef);
int TexRef_GetClutSize(TexRef *texRef);
Texture *TexRef_GetTexture(TexRef *texRef);
void TexRef_QueueClut(TexRef *texRef);
void TexRef_QueueImage(TexRef *texRef, int arg1);
void TexRef_SetTexture(TexRef *texRef, void *texture);
unsigned int *TexRef_WriteClutCmds(TexRef *texRef, unsigned int *cursor);
unsigned int *TexRef_WriteImageCmds(TexRef *texRef, unsigned int *cursor, int unused);
#ifdef __cplusplus
}
#endif

#endif
