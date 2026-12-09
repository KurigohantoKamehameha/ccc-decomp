#include "game/save.h"
struct O { int a; int f4; };
extern void *D_08A27468;
void func_0882C4F0(void *, int); void func_08960C58(struct O *); void func_08964070(struct O *);
void func_0895E7F4(struct O *o){ func_0882C4F0(D_08A27468, 0); if (!(o->f4 & 1)) func_08960C58(o); else if (g_GameState.flags & 0x40) func_08964070(o); else func_08960C58(o); }
