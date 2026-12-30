#ifndef GAME_OPTION_MENU_FUNCS_H
#define GAME_OPTION_MENU_FUNCS_H

#include "game/bool.h"
#include "game/screen_state.h"

typedef struct OptionMenu OptionMenu;
typedef struct OptionMenuParams OptionMenuParams;
typedef struct SaveConfig SaveConfig;

#ifdef __cplusplus
extern "C" {
#endif
void OptionMenu_ApplyVolume(OptionMenu *optionMenu, SaveConfig *saveConfig);
void OptionMenu_CallState(const void *state, void *menu);
void OptionMenu_Close(void);
OptionMenu *OptionMenu_Ctor(OptionMenu *menu, int k);
void OptionMenu_Draw(OptionMenu *optionMenu);
void OptionMenu_Dtor(OptionMenu *menu, int flags);
void OptionMenu_Finish(OptionMenu *menu);
int OptionMenu_IsDone(void);
int OptionMenu_IsReady(void);
void OptionMenu_LoadAssets(OptionMenu *menu);
void OptionMenu_LoadConfig(OptionMenu *menu);
void OptionMenu_LoadPack(OptionMenu *menu);
void OptionMenu_ReleasePack(OptionMenu *menu);
void OptionMenu_SetParam(void *state, const OptionMenuParams *optionMenuParams);
void OptionMenu_SetPhase(ScreenState *screenState, int phase);
void OptionMenu_SetStageParts(OptionMenu *optionMenu);
void OptionMenu_Start(void);
void OptionMenu_StaticInit(void);
void OptionMenu_Unload(int menu);
void OptionMenu_Update(OptionMenu *optionMenu);
void OptionMenu_UpdateClose(OptionMenu *menu);
void OptionMenu_UpdateMain(OptionMenu *optionMenu);
void OptionMenu_UpdateOpen(OptionMenu *menu);
#ifdef __cplusplus
bool OptionMenu_IsState(ScreenState *state, ScreenStateFunc method);
bool OptionMenu_Open(int layer);
void OptionMenu_SetState(ScreenState *state, ScreenStateFunc method, bool force);
void OptionMenu_SetStateRef(ScreenState *state, const ScreenStateFunc *method, bool force);
bool OptionMenu_StateRefEquals(const ScreenState *state, const ScreenStateFunc *method);
}
#endif

#endif
