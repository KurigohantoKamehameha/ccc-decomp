#ifndef GAME_SG_PACK_FUNCS_H
#define GAME_SG_PACK_FUNCS_H

#include "game/bool.h"

typedef struct SgPack SgPack;

#ifdef __cplusplus
extern "C" {
#endif
void *SgPack_Ctor(SgPack *pack);
void SgPack_Delete(void);
void SgPack_Dtor(void *p, int flag);
void SgPack_Free(SgPack *pack);
int SgPack_GetImage(void);
int SgPack_GetImageId(SgPack *pack);
int SgPack_IsLoaded(void);
int SgPack_IsReady(SgPack *pack);
void SgPack_Release(void);
int SgPack_Request(void);
int SgPack_StartLoad(SgPack *paths);
void SgPack_Update(void);
void SgPack_UpdateLoad(SgPack *pack);
#ifdef __cplusplus
bool SgPack_Create(void);
}
#endif

#endif
