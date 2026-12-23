#include "game/funcs.h"
struct R { void* f0; };
extern "C" void ColorAnim_Unload(R*);
extern "C" void ColorAnim_Dtor(R* r, int flag){ if (r) { ColorAnim_Unload(r); if (flag & 1) Heap_FreeOrFail(Heap_Get(3), r); } }
