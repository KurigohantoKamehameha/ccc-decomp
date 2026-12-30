#ifndef GAME_HUD_TEXT_FUNCS_H
#define GAME_HUD_TEXT_FUNCS_H

typedef struct HudText HudText;

#ifdef __cplusplus
extern "C" {
#endif
void HudText_Clear(HudText *text);
void *HudText_Ctor(void *text);
void HudText_Set(HudText *hudText, int text, int frames);
#ifdef __cplusplus
}
#endif

#endif
