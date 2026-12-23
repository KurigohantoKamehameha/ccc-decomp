#include "game/funcs.h"
#include "game/protos.h"
struct Obj { char pad[0x48]; int state; int pad2; char sub[1]; };
extern "C" void func_0896C314(int);
extern "C" void InstallNotice_Open(Obj* o, int skip){ if (!skip) Surface_SetResource(o->sub, 0x1340059); o->state = 1; func_0896C314(1); Se_Play(7); }
