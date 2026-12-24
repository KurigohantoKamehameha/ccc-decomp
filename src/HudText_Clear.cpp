#include "game/hud_help.h"
#include "game/hud_text_funcs.h"

void HudText_Clear(HudText *text)
{
    text->text = 0;
    text->f4 = 0;
    text->step = -1;
    text->frames = 0;
}
