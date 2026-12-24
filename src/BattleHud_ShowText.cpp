#include "game/battle_hud.h"
#include "game/battle_hud_funcs.h"

extern "C" int HudText_Clear(void *);
extern "C" int HudText_Set(void *, int, int);

void BattleHud_ShowText(BattleHud *hud, int p1, int frames)
{
    HudText_Clear(((char *)&hud->message));
    HudText_Set(((char *)&hud->message), p1, frames);
}
