#ifndef GAME_STATUS_MENU_FUNCS_H
#define GAME_STATUS_MENU_FUNCS_H

struct Board;
struct MethodPtr;
struct Panel;
struct ScreenState;
struct ScreenStateRef;
struct StatusMenu;
struct StatusPlayerPanel;
struct StatusServantPanel;
struct Surface;

extern "C" {
void StatusMenu_CallState(const void *f, StatusMenu *statusMenu);
void StatusMenu_Close(void);
char *StatusMenu_Ctor(char *s);
void StatusMenu_Draw(int menu);
void StatusMenu_DrawExtraPanel(void *oArg);
void StatusMenu_DrawPlayerPanel(Panel *panel);
void StatusMenu_DrawServantPanel(Board *board);
void StatusMenu_DrawServantProfile(void *menu);
void StatusMenu_Dtor(int param_1, unsigned int param_2);
void StatusMenu_Finish(StatusMenu *menu);
int StatusMenu_GetServantTextId(void *self, int kind, int level);
int StatusMenu_IsDone(void);
int StatusMenu_IsReady(void);
void StatusMenu_LoadAssets(StatusMenu *menu);
void StatusMenu_LoadPack(StatusMenu *menu);
bool StatusMenu_Open(void);
void StatusMenu_ReleaseExtraPanel(int arg0);
int StatusMenu_ReleaseGauges(StatusPlayerPanel *panel);
int StatusMenu_ReleasePack(StatusMenu *menu);
int StatusMenu_ReleaseServantGauges(StatusServantPanel *panel);
void StatusMenu_SetParam(void *oArg, const void *vArg);
void StatusMenu_SetPhase(ScreenState *screenState, int x);
void StatusMenu_SetStateRef(ScreenStateRef *screenStateRef, const MethodPtr *methodPtr, bool force);
void StatusMenu_SetupExtraSurfaces(Surface *surfaces);
void StatusMenu_SetupServantSurfaces(StatusServantPanel *panel);
void StatusMenu_SetupSurfaces(Panel *panel);
void StatusMenu_Start(void);
int StatusMenu_StateRefEquals(void *arg0, const MethodPtr *methodPtr);
void StatusMenu_StaticInit(void);
void StatusMenu_Unload(int arg0);
void StatusMenu_Update(StatusMenu *menu);
void StatusMenu_UpdateClose(void *oArg);
void StatusMenu_UpdateMain(StatusMenu *menu);
void StatusMenu_UpdateOpen(StatusMenu *status);
void StatusMenu_UpdateServantPanel(StatusMenu *statusMenu);
}

#endif
