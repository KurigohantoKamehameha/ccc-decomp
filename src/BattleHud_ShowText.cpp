#include "game/battle_hud.h"

extern "C" int HudText_Clear(void *);
extern "C" int HudText_Set(void *, int, int);

extern "C" int BattleHud_ShowText(BattleHud *hud, int p1, int frames)
{
    HudText_Clear(((char *)&hud->message));
    int result = HudText_Set(((char *)&hud->message), p1, frames);
    return result;
}
