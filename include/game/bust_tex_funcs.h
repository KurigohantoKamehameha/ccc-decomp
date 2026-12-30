#ifndef GAME_BUST_TEX_FUNCS_H
#define GAME_BUST_TEX_FUNCS_H

#ifdef __cplusplus
extern "C" {
#endif
void BustTex_BuildFieldPath(char *p, unsigned int size, int kind);
int BustTex_FindIdByPath(const char *s);
int BustTex_FindVariantByPath(const char *name);
int BustTex_GetPath(int id);
#ifdef __cplusplus
}
#endif

#endif
