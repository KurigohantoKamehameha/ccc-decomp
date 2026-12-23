#include "game/material_anim.h"

struct Key { float t; int a, b; };
struct Tr { int w[8]; int n; int p; Key* keys; int p2; };
struct K { int a, b; float f8; int c, d; Tr* f14; };

extern "C" void MaterialAnim_Relocate(MaterialAnim*);
extern "C" int MaterialAnim_SetData(MaterialAnim* r, K* k){ if (!k) return 0; r->data = k; MaterialAnim_Relocate(r); return 1; }
