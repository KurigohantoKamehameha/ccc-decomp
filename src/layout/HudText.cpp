#include "game/hud_help.h"
#include "game/hud_text_funcs.h"

void *HudText_Ctor(void *text)
{
    HudText_Clear((HudText *)text);
    return text;
}

void HudText_Clear(HudText *text)
{
    text->text = 0;
    text->f4 = 0;
    text->step = -1;
    text->frames = 0;
}

void HudText_Set(HudText *text, int p1, int frames)
{
    text->text = p1;
    text->step = 0;
    text->frames = frames;
}
