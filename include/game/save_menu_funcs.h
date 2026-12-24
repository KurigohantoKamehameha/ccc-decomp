#ifndef GAME_SAVE_MENU_FUNCS_H
#define GAME_SAVE_MENU_FUNCS_H

struct MethodPtr;
struct Panel;
struct SaveMenu;
struct SaveMenuParams;
struct ScreenState;
struct ScreenStateRef;

extern "C" {
void SaveMenu_CallState(const void *f, Panel *o);
int SaveMenu_CanSaveHere(SaveMenu *menu);
void SaveMenu_Close(void);
SaveMenu *SaveMenu_Ctor(SaveMenu *screen, int kind, int first, int second);
void SaveMenu_Draw(SaveMenu *menu);
void SaveMenu_Dtor(int param_1, unsigned int param_2);
void SaveMenu_Finish(SaveMenu *menu);
int SaveMenu_GetDecideMotion(SaveMenu *saveMenu);
int SaveMenu_HasTwoEntries(SaveMenu *menu);
int SaveMenu_IsDone(void);
int SaveMenu_IsReady(void);
void SaveMenu_LoadAssets(SaveMenu *menu);
void SaveMenu_LoadPack(SaveMenu *menu);
void SaveMenu_MoveCursorPart(SaveMenu *menu);
bool SaveMenu_Open(int kind, int first, int second);
int SaveMenu_ReleasePack(SaveMenu *menu);
void SaveMenu_SetParam(void *state, const SaveMenuParams *saveMenuParams);
void SaveMenu_SetPhase(ScreenState *screenState, int x);
void SaveMenu_SetStateRef(ScreenStateRef *screenStateRef, const MethodPtr *methodPtr, bool force);
void SaveMenu_Start(void);
int SaveMenu_StateRefEquals(void *arg0, const MethodPtr *methodPtr);
void SaveMenu_StaticInit(void);
void SaveMenu_Unload(SaveMenu *menu);
void SaveMenu_Update(SaveMenu *menu);
void SaveMenu_UpdateAutoSave(SaveMenu *menu);
void SaveMenu_UpdateClose(SaveMenu *menu);
void SaveMenu_UpdateMain(SaveMenu *menu);
void SaveMenu_UpdateOpen(SaveMenu *menu);
void SaveMenu_UpdateTwoEntryMain(SaveMenu *saveMenu);
}

#endif
