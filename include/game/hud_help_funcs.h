#ifndef GAME_HUD_HELP_FUNCS_H
#define GAME_HUD_HELP_FUNCS_H

struct HudHelp;

extern "C" {
void HudHelp_Clear(HudHelp *help);
HudHelp *HudHelp_Ctor(HudHelp *help);
void HudHelp_Set(HudHelp *help, int kind, int side, int text);
}

#endif
