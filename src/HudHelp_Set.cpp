#include "game/hud_help.h"
#include "game/hud_help_funcs.h"

void HudHelp_Set(HudHelp *help, int kind, int side, int text)
{
    help->frame = 0;
    help->side = side;
    help->text = text;
    help->kind = kind;
}
