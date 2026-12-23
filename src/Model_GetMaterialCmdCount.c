#include "game/model.h"
#include "game/tex_ref.h"
struct E60 { int w[11]; int f2C; int w2[3]; };
struct Sk { int a[5]; struct E60 *f14; };


int TexRef_GetClutCmdCount(struct TexRef *);
int Model_GetMaterialCmdCount(struct Model *o, int i){ int j = ((struct Sk *)o->data)->f14[i].f2C; int n = 9; if (j != -1) { n = TexRef_GetClutCmdCount(&((struct TexRef *)o->textures)[j]) + 14; n += 2; return n + 1; } return n; }
