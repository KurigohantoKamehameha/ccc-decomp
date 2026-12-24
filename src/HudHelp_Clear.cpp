#include "game/hud_help.h"
#include "game/hud_help_funcs.h"

void HudHelp_Clear(HudHelp *help)
{
    help->kind = -1;
    help->frame = -1;
    help->side = -1;
    help->text = -1;
}
