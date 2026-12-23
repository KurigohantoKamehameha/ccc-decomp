#include "game/funcs.h"
#include "game/material_anim.h"
struct Key { float t; int a, b; };
struct Tr { int w[8]; int n; int p; Key* keys; int p2; };
struct K { int a, b; float f8; int c, d; Tr* f14; };

extern "C" void MaterialAnim_Release(MaterialAnim* r){ if (r->data) { File_Free((int)(r->data)); r->data = 0; } }
