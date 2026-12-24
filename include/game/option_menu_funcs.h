#ifndef GAME_OPTION_MENU_FUNCS_H
#define GAME_OPTION_MENU_FUNCS_H

typedef struct MethodPtr MethodPtr;
typedef struct OptionMenu OptionMenu;
typedef struct OptionMenuParams OptionMenuParams;
typedef struct SaveConfig SaveConfig;
typedef struct ScreenState ScreenState;
typedef struct ScreenStateRef ScreenStateRef;

#ifdef __cplusplus
extern "C" {
#endif
void OptionMenu_ApplyVolume(OptionMenu *optionMenu, SaveConfig *saveConfig);
void OptionMenu_CallState(const void *f, void *o);
void OptionMenu_Close(void);
OptionMenu *OptionMenu_Ctor(OptionMenu *menu, int k);
void OptionMenu_Draw(OptionMenu *optionMenu);
void OptionMenu_Dtor(OptionMenu *menu, int f);
void OptionMenu_Finish(OptionMenu *menu);
int OptionMenu_IsDone(void);
int OptionMenu_IsReady(void);
void OptionMenu_LoadAssets(OptionMenu *menu);
void OptionMenu_LoadConfig(OptionMenu *screen);
void OptionMenu_LoadPack(OptionMenu *menu);
int OptionMenu_ReleasePack(OptionMenu *menu);
void OptionMenu_SetParam(void *state, const OptionMenuParams *optionMenuParams);
void OptionMenu_SetPhase(ScreenState *screenState, int x);
void OptionMenu_SetStageParts(OptionMenu *optionMenu);
int OptionMenu_StateRefEquals(void *arg0, const MethodPtr *methodPtr);
void OptionMenu_StaticInit(void);
void OptionMenu_Unload(int arg0);
void OptionMenu_Update(OptionMenu *optionMenu);
void OptionMenu_UpdateClose(OptionMenu *menu);
void OptionMenu_UpdateMain(OptionMenu *optionMenu);
void OptionMenu_UpdateOpen(OptionMenu *screen);
#ifdef __cplusplus
bool OptionMenu_IsState(void *s, MethodPtr v);
bool OptionMenu_Open(int a);
void OptionMenu_SetState(void *s, MethodPtr v, bool b);
void OptionMenu_SetStateRef(ScreenStateRef *screenStateRef, const MethodPtr *methodPtr, bool force);
}
#endif

#endif
