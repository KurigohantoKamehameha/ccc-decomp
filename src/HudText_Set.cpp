#include "game/hud_help.h"

extern "C" void HudText_Set(HudText *text, int p1, int frames)
{
    text->text = p1;
    text->step = 0;
    text->frames = frames;
}
