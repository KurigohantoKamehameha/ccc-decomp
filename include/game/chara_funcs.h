#ifndef GAME_CHARA_FUNCS_H
#define GAME_CHARA_FUNCS_H

#include "game/addr.h"
#include "game/bool.h"

typedef struct Actor Actor;
typedef struct AttackOwner AttackOwner;
typedef struct BattleUnit BattleUnit;
typedef struct CharaTextures CharaTextures;
typedef struct CharacterData CharacterData;
typedef struct Model Model;

#ifdef __cplusplus
extern "C" {
#endif
void Chara_AddHp(Actor *actor, int change);
void Chara_AddHpRatio(Actor *actor, float ratio);
void Chara_AddMp(Actor *actor, int change);
void Chara_AddMpRatio(Actor *actor, float ratio);
int Chara_CountSkills(Addr actor);
void Chara_FillHp(Actor *actor, unsigned char skips, int unused);
void Chara_FillMp(Actor *actor, unsigned char skips, int unused);
int Chara_FindIdByName(const char *name);
void Chara_FreeDungeonIcon(int charaId, int costume, unsigned char unused);
void Chara_FreeTextures(CharaTextures *set);
int Chara_GetAgility(Actor *actor);
short Chara_GetAilmentResist(Actor *actor);
int Chara_GetBaseId(Actor *actor);
int Chara_GetDropId(Actor *actor, int alternate);
int Chara_GetDropKind(Actor *actor, int alternate);
short Chara_GetDropRate(Actor *actor);
short Chara_GetEffectResist2(Actor *actor);
short Chara_GetEffectResist3(Actor *actor);
short Chara_GetEffectResist4(Actor *actor);
short Chara_GetEffectResist5(Actor *actor);
int Chara_GetEndurance(Actor *actor);
short Chara_GetExp(Actor *actor);
int Chara_GetExtraSkill(Actor *actor, int index, unsigned char mode);
int Chara_GetGalleryRank(int kind);
int Chara_GetHp(Actor *actor);
float Chara_GetHpPercent(Actor *actor);
int Chara_GetInfoRank(int source, int kind, int alternate, int maximum, int skipBonus);
int Chara_GetKind(Actor *actor);
int Chara_GetLevel(Actor *actor);
int Chara_GetLuck(Actor *actor);
int Chara_GetMagic(Actor *actor);
int Chara_GetMainSkill(Actor *actor, int index, unsigned char skipCheck, unsigned char variant);
int Chara_GetMaxHp(Actor *actor);
int Chara_GetMaxMp(Actor *actor);
short Chara_GetMoney(Actor *actor);
int Chara_GetMp(Actor *actor);
float Chara_GetMpPercent(Actor *actor);
int Chara_GetParamId(Actor *actor);
short Chara_GetRareDropRate(Actor *actor);
int Chara_GetScaledMaxHp(Actor *actor, int unused);
int Chara_GetSkill(Actor *actor, int index, unsigned char skipCheck, bool variant);
const char *Chara_GetName(int charaId);
int Chara_GetSpecialSkill(Actor *actor, unsigned char skipCheck, unsigned char variant, int unused);
int Chara_GetStrength(Actor *actor);
void Chara_InitCommon(void);
void Chara_InitDataList(void);
void Chara_InitMp(Actor *actor);
void Chara_LoadAtk(AttackOwner *actor);
void Chara_LoadCamBank(BattleUnit *unit);
CharacterData *Chara_LoadData(int id, unsigned int flags, int arg10, int arg0C, unsigned char mode);
void Chara_LoadDungeonIcon(int id, int variant, unsigned char isEx, unsigned char async);
void Chara_LoadModelFiles(CharacterData *model, int flags, int unused, int motion, unsigned char async);
void Chara_LoadMotion(Actor *actor);
void *Chara_LoadTextures(int character, int variant, int kind, Model *slot, unsigned char mode);
int Chara_PickSkillCmd(Actor *actor, int kind);
void Chara_RecalcMaxMp(Actor *actor, unsigned char mode);
void Chara_ReleaseCommon(void);
void Chara_ReleaseMotion(Actor *actor);
void Chara_ReleaseResources(Actor *actor, unsigned char full);
void Chara_SetDeathTextures(void *set, int index);
void Chara_SetHp(Actor *actor, int health);
void Chara_SetLevel(Actor *actor, int v);
void Chara_SetMaterialAnimById(Actor *owner, Model *model, void *request);
void Chara_SetMaxHp(Actor *actor, int maximum);
void Chara_SetMp(Actor *actor, int value);
void Chara_SetCharaId(Actor *actor, int charaId);
void Chara_SetTaskEnabled(unsigned char isEnabled);
#ifdef __cplusplus
void Chara_InitParams(Actor *actor, int level, void *data, bool ownsData);
Actor *Chara_LoadModel(int side, int kind, int id, int slot, Addr charaId, bool player, Addr params, int arg7, int unused, int variantIndex, int variant, bool quiet, bool force, bool isEx, bool async);
}
#endif

#endif
