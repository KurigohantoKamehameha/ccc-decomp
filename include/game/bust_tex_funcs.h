#ifndef GAME_BUST_TEX_FUNCS_H
#define GAME_BUST_TEX_FUNCS_H

#include "game/addr.h"

#ifdef __cplusplus
extern "C" {
#endif
void BustTex_BuildFieldPath(char *p, unsigned int size, int kind);
int BustTex_FindIdByPath(const char *s);
int BustTex_FindVariantByPath(const char *name);
Addr BustTex_GetPath(int id);
#ifdef __cplusplus
}
#endif

#endif
