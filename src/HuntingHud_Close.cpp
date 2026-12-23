#include "game/funcs.h"
struct B { char pad[0x44]; virtual ~B(); };
struct C : B { int f48; };
extern "C" C *D_08A29430;
extern "C" void HuntingHud_Close(void){ if (D_08A29430) { TexBank_Free(0x100); delete D_08A29430; D_08A29430 = 0; } }
