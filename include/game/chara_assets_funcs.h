#ifndef GAME_CHARA_ASSETS_FUNCS_H
#define GAME_CHARA_ASSETS_FUNCS_H

#include "game/bool.h"

typedef struct CharacterAssets CharacterAssets;

#ifdef __cplusplus
extern "C" {
#endif
void *CharaAssets_Ctor(CharacterAssets *assets);
void CharaAssets_Delete(void);
void CharaAssets_Dtor(void *p, int flag);
void CharaAssets_Free(void);
void CharaAssets_FreeAll(CharacterAssets *assets);
int CharaAssets_GetPartnerId(CharacterAssets *assets);
int CharaAssets_GetPartnerImage(void);
int CharaAssets_GetPlayerId(CharacterAssets *assets);
int CharaAssets_GetPlayerImage(void);
int CharaAssets_IsLoaded(void);
int CharaAssets_IsReady(CharacterAssets *assets);
int CharaAssets_StartLoad(CharacterAssets *assets);
int CharaAssets_Request(void);
void CharaAssets_Update(void);
void CharaAssets_UpdateLoad(CharacterAssets *assets);
#ifdef __cplusplus
bool CharaAssets_Create(void);
}
#endif

#endif
