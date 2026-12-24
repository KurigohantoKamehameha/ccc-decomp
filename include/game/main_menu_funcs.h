#ifndef GAME_MAIN_MENU_FUNCS_H
#define GAME_MAIN_MENU_FUNCS_H

typedef struct AssetSelection AssetSelection;
typedef struct Layout Layout;
typedef struct MainMenu MainMenu;
typedef struct MainMenuParams MainMenuParams;
typedef struct MainMenuView MainMenuView;
typedef struct MethodPtr MethodPtr;
typedef struct ScreenState ScreenState;
typedef struct ScreenStateRef ScreenStateRef;

#ifdef __cplusplus
extern "C" {
#endif
void MainMenu_CallState(const void *f, void *o);
void MainMenu_CloseStub(void *arg0);
int MainMenu_CountItem(void *s, int kind, int id);
int MainMenu_CountRoundTriggers(void *context);
MainMenu *MainMenu_Ctor(MainMenu *menu);
void MainMenu_DisableFieldUi(void);
void MainMenu_Draw(MainMenuView *menu);
int MainMenu_DrawCallback(int z, void *p);
void MainMenu_DrawTextAtPart(MainMenu *hud, int id, int fallback, const char *part);
void MainMenu_DrawWidgets(Layout *widgets);
void MainMenu_Dtor(char *s, int flags);
void MainMenu_EnableFieldUi(void);
void *MainMenu_GetInstance(void);
int MainMenu_InitGlobal(void);
void MainMenu_InitWidgets(Layout *widgets);
int MainMenu_IsLeaveDone(MainMenu *menu);
void MainMenu_IsReturnDone(MainMenu *menu);
unsigned char MainMenu_IsSaveFinished(void);
int MainMenu_LoadAssets(void);
char *MainMenu_MakeSgPakName(AssetSelection *assetSelection);
char *MainMenu_MakeSgTxbPath(AssetSelection *assetSelection);
void MainMenu_PlayLeave(Layout *set);
void MainMenu_PlayReturn(MainMenu *menu);
void MainMenu_PollPacks(void);
void MainMenu_Release(int *menu);
void MainMenu_RequestEquip(MainMenu *menu);
void MainMenu_ResetAndReleaseEquip(void);
void MainMenu_ResetSelection(void *p0Arg);
void MainMenu_SetParam(void *state, const MainMenuParams *mainMenuParams);
void MainMenu_SetPhase(ScreenState *screenState, int x);
void MainMenu_SetupLayouts(MainMenu *menu);
void MainMenu_Unload(void);
void MainMenu_UpdateDigits(unsigned char *screen);
void MainMenu_UpdateEquip(MainMenu *menu);
void MainMenu_UpdateItem(MainMenu *menu);
void MainMenu_UpdateLayout(Layout *layout, int b, int c, int d);
void MainMenu_UpdateMain(void *menu);
void MainMenu_UpdateSave(MainMenu *menu);
void MainMenu_UpdateSg(MainMenu *menu);
void MainMenu_UpdateStatus(MainMenu *menu);
void MainMenu_UpdateWidgets(Layout *widgets);
#ifdef __cplusplus
void MainMenu_SetState(void *s, MethodPtr v, bool b);
void MainMenu_SetStateRef(ScreenStateRef *screenStateRef, const MethodPtr *methodPtr, bool force);
}
#endif

#endif
