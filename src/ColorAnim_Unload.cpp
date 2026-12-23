#include "game/funcs.h"
struct R { void* f0; };
extern "C" void ColorAnim_Unload(R* r){ if (r->f0) { File_Free((int)(r->f0)); r->f0 = 0; } }
