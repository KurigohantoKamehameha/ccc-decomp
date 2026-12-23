#include "game/script.h"

struct Script;
struct BS { char pad00[0x58]; int target; char pad5C[0x10C8]; int index; Script *script; const int *offsets; char pad1130[0x1B8]; int f12E8; };
extern "C" { int func_0884270C(BS *, int); void Script_PrepareSub(Script *, int); void Script_StopSub(Script *, int); }
extern "C" void func_08841760(BS *b, int act)
{
    if (act == -1 || act == 0x29) return;
    b->index = func_0884270C(b, act);
    Script_PrepareSub(b->script, b->offsets[act]);
    Script_StopSub(b->script, 0);
    b->target = -1;
    b->f12E8 = 0;
}
