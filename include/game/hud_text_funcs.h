#ifndef GAME_HUD_TEXT_FUNCS_H
#define GAME_HUD_TEXT_FUNCS_H

struct HudText;

extern "C" {
void HudText_Clear(HudText *text);
void *HudText_Ctor(void *text, int b, int c, int d);
void HudText_Set(HudText *text, int p1, int frames);
}

#endif
