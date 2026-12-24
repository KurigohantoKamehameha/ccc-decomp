#ifndef GAME_SG_ASSET_FUNCS_H
#define GAME_SG_ASSET_FUNCS_H

struct SgAsset;

extern "C" {
SgAsset *SgAsset_Init(SgAsset *asset);
int SgAsset_IsLoaded(SgAsset *asset);
void SgAsset_Release(SgAsset *asset);
bool SgAsset_Request(void *assetArg, int kind, int who);
void SgAsset_Update(SgAsset *asset);
}

#endif
