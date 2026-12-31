#ifndef GAME_CHARA_PACK_FUNCS_H
#define GAME_CHARA_PACK_FUNCS_H

#include "game/addr.h"
#include "game/bool.h"
typedef union CharaPackEntry CharaPackEntry;
typedef struct CharaPackInfo CharaPackInfo;
typedef struct CharaPackVector CharaPackVector;
typedef struct CharaPackView CharaPackView;

#ifdef __cplusplus
extern "C" {
#endif
void CharaPack_CreateEntries(void);
CharaPackEntry *CharaPack_FindByCharaId(int id);
bool CharaPack_GetAltData(int id);
int CharaPack_HasCharaId(int id);
int CharaPack_IsRequestComplete(CharaPackInfo *charaPackInfo);
void CharaPack_Release(CharaPackView *e);
void CharaPack_Release2(CharaPackEntry *charaPackEntry);
void CharaPack_Release2ByCharaId(int id);
void CharaPack_ReleaseByCharaId(int id);
void CharaPack_ReleaseByKind(int id);
void CharaPack_ReloadByName(const char *name);
void CharaPack_Request(CharaPackInfo *charaPackInfo);
void CharaPack_RequestByName(CharaPackInfo *info, Addr id, int variant);
void CharaPack_RequestNew(const char *charaId, int variant);
void CharaPack_ResetAll(void);
void CharaPack_ResetBySecondaryId(int id);
void CharaPack_SaveTransformById(int id);
void CharaPack_SetAliasById(int id, int *alias);
void CharaPack_SetBattleEnemyId(int id, int value);
void CharaPack_SetPosition(int id, const CharaPackVector *value);
void CharaPack_SetRotation(int id, const CharaPackVector *value);
void CharaPack_SetScriptMarker(int id, int value);
void CharaPack_Spawn(int side, int slot, int character, int kind, int f, Addr g, bool h, Addr i, int j, int k, int variant, int m, int spawn, bool o, bool p, bool immediate, bool skipPack, bool s, bool t);
void CharaPack_UnloadByCharaId(int id);
void CharaPack_UpdateAll(void);
#ifdef __cplusplus
}
#endif

#endif
