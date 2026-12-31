#ifndef GAME_HUNTING_HUD_FUNCS_H
#define GAME_HUNTING_HUD_FUNCS_H

#include "game/addr.h"

typedef struct HuntingHud HuntingHud;

#ifdef __cplusplus
extern "C" {
#endif
void HuntingHud_ClearHidden(void);
void HuntingHud_Close(void);
HuntingHud *HuntingHud_Ctor(HuntingHud *huntingHud);
void HuntingHud_Draw(Addr hud, int x, int y, int alpha);
void HuntingHud_DrawCounts(HuntingHud *huntingHud, int unused, int unused2, int unused3);
void HuntingHud_Dtor(HuntingHud *huntingHud, int flags);
void HuntingHud_Hide(void);
void HuntingHud_SetHidden(void);
void HuntingHud_Show(void);
void HuntingHud_Start(HuntingHud *hud);
void HuntingHud_UpdateStub(void);
#ifdef __cplusplus
}
#endif

#endif
