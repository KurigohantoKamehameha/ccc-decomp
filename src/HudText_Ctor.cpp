#include "game/hud_text_funcs.h"

void *HudText_Ctor(void *text, int b, int c, int d)
{
    HudText_Clear((HudText *)text);
    return text;
}
