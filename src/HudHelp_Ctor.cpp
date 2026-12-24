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
