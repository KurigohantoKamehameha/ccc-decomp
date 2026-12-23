#include "game/funcs.h"
struct B { char pad[0x44]; virtual ~B(); };
struct C : B { int f48; };
extern "C" C *g_HuntingHud;
extern "C" void HuntingHud_Close(void){ if (g_HuntingHud) { TexBank_Free(0x100); delete g_HuntingHud; g_HuntingHud = 0; } }
