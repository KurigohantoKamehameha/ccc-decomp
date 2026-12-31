#include "game/addr.h"
#include "game/beginning.h"
#include "game/hud_funcs.h"
#include "game/hud_help.h"
#include "game/hud_text_funcs.h"
#include "game/layout_funcs.h"
#include "game/libc_funcs.h"
#include "game/mob_funcs.h"
#include "game/shop.h"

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

void HudText_Set(HudText *hudText, Addr text, int frames)
{
    hudText->text = text;
    hudText->step = 0;
    hudText->frames = frames;
}

void Hud_SetRemainingDigits(Beginning *beginning, int count)
{
    int digits[10] = {
        0x10B0031, 0x10B0032, 0x10B0033, 0x10B0034, 0x10B0035, 0x10B0036, 0x10B0037, 0x10B0038, 0x10B0039, 0x10B003A};
    char text[0x20];
    int part;
    sprintf(text, "%03d", count);
    part = Mob_FindPart(beginning->mob->layout, "rem_no00");
    if (part != -1)
        Mob_SetPartImage(beginning->mob->layout, part, 0, digits[text[0] - '0']);
    part = Mob_FindPart(beginning->mob->layout, "rem_no01");
    if (part != -1)
        Mob_SetPartImage(beginning->mob->layout, part, 0, digits[text[1] - '0']);
    part = Mob_FindPart(beginning->mob->layout, "rem_no02");
    if (part != -1)
        Mob_SetPartImage(beginning->mob->layout, part, 0, digits[text[2] - '0']);
}
