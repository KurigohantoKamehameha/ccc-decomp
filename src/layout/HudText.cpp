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

void HudText_Set(HudText *text, int p1, int frames)
{
    text->text = p1;
    text->step = 0;
    text->frames = frames;
}

void Hud_SetRemainingDigits(Beginning *beginning, int n)
{
    int digits[10] = {
        0x10B0031, 0x10B0032, 0x10B0033, 0x10B0034, 0x10B0035, 0x10B0036, 0x10B0037, 0x10B0038, 0x10B0039, 0x10B003A};
    char buf[0x20];
    int p;
    sprintf(buf, "%03d", n);
    p = Mob_FindPart((Script *)(((Beginning *)beginning)->mob->layout), "rem_no00");
    if (p != -1)
        Mob_SetPartImage((Script *)(((Beginning *)beginning)->mob->layout), p, 0, digits[buf[0] - '0']);
    p = Mob_FindPart((Script *)(((Beginning *)beginning)->mob->layout), "rem_no01");
    if (p != -1)
        Mob_SetPartImage((Script *)(((Beginning *)beginning)->mob->layout), p, 0, digits[buf[1] - '0']);
    p = Mob_FindPart((Script *)(((Beginning *)beginning)->mob->layout), "rem_no02");
    if (p != -1)
        Mob_SetPartImage((Script *)(((Beginning *)beginning)->mob->layout), p, 0, digits[buf[2] - '0']);
}
