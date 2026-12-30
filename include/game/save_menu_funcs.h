#ifndef GAME_SAVE_MENU_FUNCS_H
#define GAME_SAVE_MENU_FUNCS_H

#include "game/bool.h"
#include "game/screen_state.h"

typedef struct SaveMenu SaveMenu;
typedef struct SaveMenuParams SaveMenuParams;

#ifdef __cplusplus
extern "C" {
#endif
void SaveMenu_CallState(const void *state, SaveMenu *o);
int SaveMenu_CanSaveHere(SaveMenu *menu);
void SaveMenu_Close(void);
SaveMenu *SaveMenu_Ctor(SaveMenu *menu, int kind, int resumeArea, int resumeEntry);
void SaveMenu_Draw(SaveMenu *menu);
void SaveMenu_Dtor(SaveMenu *menu, int flags);
void SaveMenu_Finish(SaveMenu *menu);
int SaveMenu_GetDecideMotion(SaveMenu *saveMenu);
int SaveMenu_HasTwoEntries(SaveMenu *menu);
int SaveMenu_IsDone(void);
int SaveMenu_IsReady(void);
void SaveMenu_LoadAssets(SaveMenu *menu);
void SaveMenu_LoadPack(SaveMenu *menu);
void SaveMenu_MoveCursorPart(SaveMenu *menu);
void SaveMenu_ReleasePack(SaveMenu *menu);
void SaveMenu_SetParam(void *state, const SaveMenuParams *saveMenuParams);
void SaveMenu_SetPhase(ScreenState *screenState, int phase);
void SaveMenu_Start(void);
void SaveMenu_StaticInit(void);
void SaveMenu_Unload(SaveMenu *menu);
void SaveMenu_Update(SaveMenu *menu);
void SaveMenu_UpdateAutoSave(SaveMenu *menu);
void SaveMenu_UpdateClose(SaveMenu *menu);
void SaveMenu_UpdateMain(SaveMenu *menu);
void SaveMenu_UpdateOpen(SaveMenu *menu);
void SaveMenu_UpdateTwoEntryMain(SaveMenu *saveMenu);
#ifdef __cplusplus
bool SaveMenu_IsState(ScreenState *state, ScreenStateFunc method);
bool SaveMenu_Open(int kind, int resumeArea, int resumeEntry);
void SaveMenu_SetState(ScreenState *state, ScreenStateFunc method, bool force);
void SaveMenu_SetStateRef(ScreenState *state, const ScreenStateFunc *method, bool force);
bool SaveMenu_StateRefEquals(const ScreenState *state, const ScreenStateFunc *method);
}
#endif

#endif
