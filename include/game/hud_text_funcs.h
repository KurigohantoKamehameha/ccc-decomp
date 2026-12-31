#ifndef GAME_HUD_TEXT_FUNCS_H
#define GAME_HUD_TEXT_FUNCS_H

#include "game/addr.h"

typedef struct HudText HudText;

#ifdef __cplusplus
extern "C" {
#endif
void HudText_Clear(HudText *text);
void *HudText_Ctor(void *text);
void HudText_Set(HudText *hudText, Addr text, int frames);
#ifdef __cplusplus
}
#endif

#endif
