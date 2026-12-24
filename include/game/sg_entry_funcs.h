#ifndef GAME_SG_ENTRY_FUNCS_H
#define GAME_SG_ENTRY_FUNCS_H

typedef struct AssetSelection AssetSelection;

#ifdef __cplusplus
extern "C" {
#endif
AssetSelection *SgEntry_Ctor(AssetSelection *selection);
void SgEntry_Dtor(AssetSelection *assetSelection, int flag);
void SgEntry_Get(AssetSelection *out, int id);
const char *SgEntry_GetCharaCode(int selection);
const int *SgEntry_GetLevelFlags(int id);
int SgEntry_GetNameImage(int id);
int SgEntry_GetTexBank(AssetSelection *entry);
int SgEntry_GetVariant(int id);
unsigned char SgEntry_IsCleared(unsigned int param_1);
int SgEntry_IsUnlocked(int k);
int SgEntry_IsUnlockedByFlag71(int k);
unsigned int SgEntry_ToIndex(unsigned int param_1);
#ifdef __cplusplus
}
#endif

#endif
