#include "game/funcs.h"
struct R { void* f0; };
extern "C" void ColorAnim_Relocate(R*);
extern "C" void ColorAnim_LoadMode4(R* r, void* src){ r->f0 = File_Load(src, 4, 0, -1, 0, 0); ColorAnim_Relocate(r); }
