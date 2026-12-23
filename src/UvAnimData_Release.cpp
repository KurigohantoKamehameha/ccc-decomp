#include "game/funcs.h"
struct K { float f0; float f4; };
struct C { char pad[0x18]; void* vt; K* f1C; };
extern "C" void UvAnimData_Release(C* c){ if (c->f1C) { File_Free((int)(c->f1C)); c->f1C = 0; } }
