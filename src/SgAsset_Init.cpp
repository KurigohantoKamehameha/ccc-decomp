#include "game/sg.h"

extern "C" SgAsset *SgAsset_Init(SgAsset *asset)
{
    asset->pakName = 0;
    asset->txbName = 0;
    asset->kind = -1;
    asset->chara = 9;
    asset->step = 0;
    asset->bank = -1;
    asset->loaded = 0;
    return asset;
}
