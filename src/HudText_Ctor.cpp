#include "game/hud_text_funcs.h"

void *HudText_Ctor(void *text)
{
    HudText_Clear((HudText *)text);
    return text;
}
