#include "game/model.h"
#include "game/tex_ref.h"
struct E60 { int w[11]; int f2C; int w2[3]; };
struct Sk { int a[5]; E60* f14; };


extern "C" int TexRef_GetClutCmdCount(TexRef*);
extern "C" int Model_GetTexCmdCount(Model* o, int i){ int n = 0; int j = ((Sk *)o->data)->f14[i].f2C; if (j != -1) n = TexRef_GetClutCmdCount(&((TexRef *)o->textures)[j]) + 7; return n + 1; }
