#include "game/funcs.h"
struct R { void* f0; };
extern "C" void func_088FAAE0(R* r){ if (r->f0) { File_Free((int)(r->f0)); r->f0 = 0; } }
