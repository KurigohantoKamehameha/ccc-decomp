extern "C" int HudText_Clear(int);
extern "C" int HudText_Set(int, int, int);
extern "C" int BattleHud_ShowText(int p0, int p1, int p2){ HudText_Clear((p0 + 1840)); int r1 = HudText_Set((p0 + 1840), p1, p2); return r1; }
