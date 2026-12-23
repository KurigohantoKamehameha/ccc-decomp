#include "game/save.h"
#include "game/bg_field.h"
extern void *D_08A27468;
void func_0882C4F0(void *, int); void BgField_DrawModels(struct BgField *); void BgField_DrawDungeon(struct BgField *);
void BgField_Draw(struct BgField *o){ func_0882C4F0(D_08A27468, 0); if (!(o->flags & 1)) BgField_DrawModels(o); else if (g_GameState.flags & 0x40) BgField_DrawDungeon(o); else BgField_DrawModels(o); }
