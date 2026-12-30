#ifndef GAME_SG_ENTRY_FUNCS_H
#define GAME_SG_ENTRY_FUNCS_H

typedef struct AssetSelection AssetSelection;

#ifdef __cplusplus
extern "C" {
#endif
AssetSelection *SgEntry_Ctor(AssetSelection *selection);
void SgEntry_Dtor(AssetSelection *assetSelection, int flag);
AssetSelection SgEntry_Get(int id);
const char *SgEntry_GetCharaCode(int entry);
const int *SgEntry_GetLevelFlags(int entry);
int SgEntry_GetNameImage(int entry);
int SgEntry_GetTexBank(AssetSelection *entry);
int SgEntry_GetVariant(int entry);
bool SgEntry_IsCleared(unsigned int id);
bool SgEntry_IsUnlocked(int entry);
int SgEntry_IsUnlockedByFlag71(int entry);
unsigned int SgEntry_ToIndex(unsigned int id);
#ifdef __cplusplus
}
#endif

#endif
