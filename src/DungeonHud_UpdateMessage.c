#include "game/dungeon_hud.h"

int DungeonHud_PopMessage(struct DungeonHud *); void func_08873E34(void *, void *, int); void func_088740E4(void *, int); int func_088740EC(void *); void func_08874300(void *);
void DungeonHud_UpdateMessage(struct DungeonHud *o){ int t; switch (o->state) { case 0: if (!DungeonHud_PopMessage(o)) break; func_08873E34(o->f14C0, o->f26B0, 0); o->f15D8 = o->f2690; o->state++; o->f2698 = 0; case 1: t = o->f2698; if ((t >= 0x1F && o->f269C) || o->f26A0 < t) { func_088740E4(o->f14C0, 3); o->state++; } else { o->f2698 = t + 1; break; } case 2: if (!func_088740EC(o->f14C0)) { o->state = 0; o->f26AC = 0; } break; } if (o->state) func_08874300(o->f14C0); }
