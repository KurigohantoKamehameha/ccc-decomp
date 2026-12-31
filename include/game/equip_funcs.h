#ifndef GAME_EQUIP_FUNCS_H
#define GAME_EQUIP_FUNCS_H

#include "game/ref.h"
#include "game/addr.h"
#include "game/bool.h"

typedef struct EquipEntry EquipEntry;
typedef struct EquipMenu EquipMenu;
typedef struct EquipParam EquipParam;

#ifdef __cplusplus
extern "C" {
#endif
void Equip_ClearSlot0(void);
void Equip_ClearSlot1(void);
int Equip_CountOwned(void);
int Equip_CountOwnedAll(void);
int Equip_CountOwnedValid(void);
EquipParam *Equip_Find(int category, int id);
int Equip_FindOwned(int group, int id, const EquipParam **entry, int *quantity);
void Equip_FormatEffectText(EquipParam *equipParam, char **number, const char **line1, const char **line2);
int Equip_GetBoostedMp(EquipParam *equip, EquipParam *replaced);
int Equip_GetBoostedMpSlot0(EquipEntry *equipEntry);
int Equip_GetBoostedMpSlot1(EquipEntry *equipEntry);
EquipParam *Equip_GetByIndex(unsigned int index);
void Equip_GetEffectIcons(EquipParam *equip, int kind, int *first, int *second);
int Equip_GetOwned(int index, const EquipParam **equipParam, Addr count);
void *Equip_GetOwnedAt(int index, int *count);
unsigned int Equip_GetOwnedCount(EquipParam *equip);
Addr Equip_GetSkillData08(EquipParam *equipParam);
void Equip_GetSkillIcons(EquipParam *equip, int tab, unsigned int *icon1, unsigned int *icon2);
int Equip_GetSkillId(EquipParam *equip);
Addr Equip_GetSkillName(EquipParam *equip);
void Equip_GetSkillTexts(EquipParam *equip, const char **name, const void *line1, const void *line2);
Addr Equip_GetSlot0(void);
Addr Equip_GetSlot1(void);
int Equip_IsEquipped(EquipEntry *entry);
int Equip_IsNotEquipped(EquipEntry *equipEntry);
unsigned char Equip_IsSame(EquipParam *equip, int *param_2);
int Equip_IsSlot0Locked(void);
int Equip_IsSlot1Locked(void);
int Equip_ListOwned(EquipEntry *out, int max, int skip);
void Equip_LoadAssets(EquipMenu *menu);
void Equip_ReleasePack(void);
void Equip_RequestPack(void);
int Equip_SetSlot0(int equip0Category, int equip0Id);
bool Equip_SetSlot1(int equip1Category, int equip1Id);
int Equip_TrySetSlot0(EquipParam *equip);
int Equip_TrySetSlot1(EquipParam *equip);
void Equip_Unload(EquipMenu *menu);
#ifdef __cplusplus
}
#endif

#endif
