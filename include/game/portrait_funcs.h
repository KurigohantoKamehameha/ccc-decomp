#ifndef GAME_PORTRAIT_FUNCS_H
#define GAME_PORTRAIT_FUNCS_H

#include "game/addr.h"

#ifdef __cplusplus
extern "C" {
#endif
void *Portrait_Find(Addr id);
void *Portrait_FindEvent(int id);
void *Portrait_FindEx(int id);
void Portrait_Free(void *id);
void Portrait_FreeEvent(int id);
int Portrait_Load(int id, void *data, int variant, unsigned char alternate, unsigned char option);
int Portrait_LoadEvent(int id, void *data, int variant);
void Portrait_LoadTexture(int bank, Addr path, Addr unused, int option);
#ifdef __cplusplus
}
#endif

#endif
