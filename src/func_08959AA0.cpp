#include "game/funcs.h"
struct S { char pad[0x50]; char v[4]; };
extern "C" void func_08959AA0(S* s){ PopupDialog_Draw(s->v); }
