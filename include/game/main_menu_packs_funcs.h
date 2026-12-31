#ifndef GAME_MAIN_MENU_PACKS_FUNCS_H
#define GAME_MAIN_MENU_PACKS_FUNCS_H

#include "game/addr.h"
#include "game/bool.h"

typedef struct CharacterAssets CharacterAssets;

#ifdef __cplusplus
extern "C" {
#endif
void *MainMenuPacks_Ctor(CharacterAssets *assets);
void MainMenuPacks_Delete(void);
void MainMenuPacks_Dtor(void *p, int flag);
int MainMenuPacks_GetPartnerId(CharacterAssets *assets);
int MainMenuPacks_GetPartnerImage(void);
int MainMenuPacks_GetPlayerId(CharacterAssets *assets);
int MainMenuPacks_GetPlayerImage(void);
int MainMenuPacks_IsLoaded(void);
int MainMenuPacks_IsReady(CharacterAssets *assets);
void MainMenuPacks_Poll(Addr assets);
void MainMenuPacks_Release(void);
int MainMenuPacks_Request(void);
int MainMenuPacks_StartLoad(CharacterAssets *assets);
void MainMenuPacks_Unload(CharacterAssets *assets);
void MainMenuPacks_Update(void);
void MainMenuPacks_UpdateLoad(CharacterAssets *assets);
#ifdef __cplusplus
bool MainMenuPacks_Create(void);
}
#endif

#endif
