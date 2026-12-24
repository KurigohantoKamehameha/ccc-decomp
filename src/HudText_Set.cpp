#include "game/hud_help.h"
#include "game/hud_text_funcs.h"

void HudText_Set(HudText *text, int p1, int frames)
{
    text->text = p1;
    text->step = 0;
    text->frames = frames;
}
