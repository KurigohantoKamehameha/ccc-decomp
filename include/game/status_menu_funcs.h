#ifndef GAME_STATUS_MENU_FUNCS_H
#define GAME_STATUS_MENU_FUNCS_H

#include "game/addr.h"
#include "game/bool.h"
#include "game/screen_state.h"

typedef struct StatusExtraPanel StatusExtraPanel;
typedef struct StatusMenu StatusMenu;
typedef struct StatusPlayerPanel StatusPlayerPanel;
typedef struct StatusServantPanel StatusServantPanel;
typedef struct Surface Surface;

#ifdef __cplusplus
extern "C" {
#endif
void StatusMenu_CallState(const void *state, StatusMenu *statusMenu);
void StatusMenu_Close(void);
char *StatusMenu_Ctor(char *s);
void StatusMenu_Draw(StatusMenu *menu);
void StatusMenu_DrawExtraPanel(StatusExtraPanel *panel);
void StatusMenu_DrawExtraProfile(StatusMenu *statusMenu);
void StatusMenu_DrawPlayerPanel(StatusPlayerPanel *panel);
void StatusMenu_DrawProfile(StatusMenu *statusMenu);
void StatusMenu_DrawServantPanel(StatusServantPanel *panel);
void StatusMenu_DrawServantProfile(void *menu);
void StatusMenu_Dtor(StatusMenu *menu, unsigned int mode);
void StatusMenu_Finish(StatusMenu *menu);
int StatusMenu_GetServantTextId(void *menu, int servantId, int costume);
int StatusMenu_IsDone(void);
int StatusMenu_IsReady(void);
void StatusMenu_LoadAssets(StatusMenu *menu);
void StatusMenu_LoadPack(StatusMenu *menu);
void StatusMenu_PositionSurfaces(StatusMenu *statusMenu);
void StatusMenu_ReleaseExtraPanel(Addr unused);
void StatusMenu_ReleaseGauges(StatusPlayerPanel *panel);
void StatusMenu_ReleasePack(StatusMenu *menu);
void StatusMenu_ReleaseServantGauges(StatusServantPanel *panel);
void StatusMenu_SetParam(void *stateArg, const void *paramsArg);
void StatusMenu_SetPhase(ScreenState *screenState, int phase);
void StatusMenu_SetupExtraSurfaces(Surface *surfaces);
void StatusMenu_SetupServantSurfaces(StatusServantPanel *panel);
void StatusMenu_SetupSurfaces(StatusMenu *panel);
void StatusMenu_Start(void);
void StatusMenu_StaticInit(void);
void StatusMenu_Unload(StatusMenu *menu);
void StatusMenu_Update(StatusMenu *menu);
void StatusMenu_UpdateClose(StatusMenu *statusMenu);
void StatusMenu_UpdateMain(StatusMenu *menu);
void StatusMenu_UpdateOpen(StatusMenu *menu);
void StatusMenu_UpdatePlayerPanel(StatusMenu *statusMenu);
void StatusMenu_UpdateServantPanel(StatusMenu *statusMenu);
#ifdef __cplusplus
bool StatusMenu_IsState(ScreenState *state, ScreenStateFunc method);
bool StatusMenu_Open(void);
void StatusMenu_SetState(ScreenState *state, ScreenStateFunc method, bool force);
void StatusMenu_SetStateRef(ScreenState *state, const ScreenStateFunc *method, bool force);
bool StatusMenu_StateRefEquals(const ScreenState *state, const ScreenStateFunc *method);
}
#endif

#endif
