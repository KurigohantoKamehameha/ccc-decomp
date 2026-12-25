#include "game/hud_help.h"
#include "game/hud_help_funcs.h"

HudHelp *HudHelp_Ctor(HudHelp *help)
{
    help->frame = -1;
    help->side = -1;
    help->text = -1;
    help->kind = -1;
    return help;
}

void HudHelp_Set(HudHelp *help, int kind, int side, int text)
{
    help->frame = 0;
    help->side = side;
    help->text = text;
    help->kind = kind;
}

void HudHelp_Clear(HudHelp *help)
{
    help->kind = -1;
    help->frame = -1;
    help->side = -1;
    help->text = -1;
}
