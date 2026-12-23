#include "game/material_anim.h"

struct Key { float t; int a, b; };
struct Tr { int w[8]; int n; int p; Key* keys; int p2; };
struct K { int a, b; float f8; int c, d; Tr* f14; };

extern "C" K* File_Load(void*, int, int, int, int, int);
extern "C" void MaterialAnim_Relocate(MaterialAnim*);
extern "C" void MaterialAnim_LoadFileMode4(MaterialAnim* r, void* src){ r->data = File_Load(src, 4, 0, -1, 0, 0); MaterialAnim_Relocate(r); }
