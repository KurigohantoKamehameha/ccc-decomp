#ifndef GAME_HUD_HELP_FUNCS_H
#define GAME_HUD_HELP_FUNCS_H

typedef struct HudHelp HudHelp;

#ifdef __cplusplus
extern "C" {
#endif
void HudHelp_Clear(HudHelp *help);
HudHelp *HudHelp_Ctor(HudHelp *help);
void HudHelp_Set(HudHelp *help, int kind, int side, int text);
#ifdef __cplusplus
}
#endif

#endif
