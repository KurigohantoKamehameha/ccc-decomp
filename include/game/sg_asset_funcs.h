#ifndef GAME_SG_ASSET_FUNCS_H
#define GAME_SG_ASSET_FUNCS_H

#include "game/bool.h"

typedef struct SgAsset SgAsset;

#ifdef __cplusplus
extern "C" {
#endif
SgAsset *SgAsset_Init(SgAsset *asset);
int SgAsset_IsLoaded(SgAsset *asset);
void SgAsset_Release(SgAsset *asset);
void SgAsset_Update(SgAsset *asset);
#ifdef __cplusplus
bool SgAsset_Request(SgAsset *asset, int kind, int chara);
}
#endif

#endif
