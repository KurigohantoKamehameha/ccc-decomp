#include "game/material_anim.h"

struct Key { float t; int a, b; };
struct Tr { int w[8]; int n; int p; Key* keys; int p2; };
struct K { int a, b; float f8; int c, d; Tr* f14; };

extern "C" float MaterialAnim_GetLength(MaterialAnim* r){ if (!((K *)r->data)) return 0.0f; return ((K *)r->data)->f8 - 1.0f; }
