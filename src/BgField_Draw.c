#include "game/save.h"
struct O { int a; int f4; };
extern void *D_08A27468;
void func_0882C4F0(void *, int); void BgField_DrawModels(struct O *); void BgField_DrawDungeon(struct O *);
void BgField_Draw(struct O *o){ func_0882C4F0(D_08A27468, 0); if (!(o->f4 & 1)) BgField_DrawModels(o); else if (g_GameState.flags & 0x40) BgField_DrawDungeon(o); else BgField_DrawModels(o); }
