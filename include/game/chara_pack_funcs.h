#ifndef GAME_CHARA_PACK_FUNCS_H
#define GAME_CHARA_PACK_FUNCS_H

typedef union CharaPackEntry CharaPackEntry;
typedef struct CharaPackInfo CharaPackInfo;
typedef struct CharaPackVector CharaPackVector;
typedef struct CharaPackView CharaPackView;

#ifdef __cplusplus
extern "C" {
#endif
int CharaPack_CreateEntries(void);
CharaPackEntry *CharaPack_FindByCharaId(int id);
int CharaPack_GetAltData(int id);
int CharaPack_HasCharaId(int id);
int CharaPack_IsRequestComplete(CharaPackInfo *charaPackInfo, int b, int c, int d);
void CharaPack_Release(CharaPackView *e);
void CharaPack_Release2(CharaPackEntry *charaPackEntry);
void CharaPack_Release2ByCharaId(int id);
void CharaPack_ReleaseByCharaId(int id);
void CharaPack_ReleaseByKind(int id);
void CharaPack_ReloadByName(const char *name);
void CharaPack_Request(CharaPackInfo *charaPackInfo);
void CharaPack_RequestByName(int param_1, int param_2, int param_3);
void CharaPack_RequestNew(const char *name, int a);
void CharaPack_ResetAll(void);
void CharaPack_ResetBySecondaryId(int id);
void CharaPack_SaveTransformById(int id);
void CharaPack_SetAliasById(int id, int *a);
void CharaPack_SetBattleEnemyId(int id, int value);
void CharaPack_SetPosition(int id, const CharaPackVector *value);
void CharaPack_SetRotation(int id, const CharaPackVector *value);
void CharaPack_SetScriptMarker(int id, int value);
void CharaPack_Spawn(int a, int b, int character, int kind, int f, int g, unsigned char h, int i, int j, int k, int variant, int m, int spawn, unsigned char o, unsigned char p, unsigned char immediate, unsigned char skipPack, unsigned char s, unsigned char t);
void CharaPack_UnloadByCharaId(int id);
void CharaPack_UpdateAll(void);
#ifdef __cplusplus
}
#endif

#endif
