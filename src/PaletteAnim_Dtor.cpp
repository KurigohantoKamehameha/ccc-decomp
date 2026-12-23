#include "game/funcs.h"
struct Y { int a, b, c; Y* link; };
struct O { char pad[0x404]; Y* f404; Y* f408; Y* cur; unsigned char col[4]; float t; float x; };
extern "C" void PaletteAnim_Dtor(O* o, int flag){ if (o) { o->cur = 0; if (flag & 1) Mem_Free(o); } }
