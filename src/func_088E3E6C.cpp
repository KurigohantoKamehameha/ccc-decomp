#include "game/funcs.h"
struct H { int a, b; void* h; };
extern "C" void func_088E3E6C(H* h){ if (h->h) { File_Free((int)(h->h)); h->h = 0; } }
