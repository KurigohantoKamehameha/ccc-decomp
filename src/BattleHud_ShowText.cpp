#include "game/battle_hud.h"

extern "C" int HudText_Clear(void *);
extern "C" int HudText_Set(void *, int, int);
extern "C" int BattleHud_ShowText(BattleHud *p0, int p1, int p2){ HudText_Clear(((char *)&p0->message)); int r1 = HudText_Set(((char *)&p0->message), p1, p2); return r1; }
