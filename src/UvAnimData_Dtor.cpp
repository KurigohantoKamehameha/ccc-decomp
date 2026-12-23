#include "game/funcs.h"
struct K { float f0; float f4; };
struct C { char pad[0x18]; void* vt; K* f1C; };
extern "C" char D_08A2D050[];
extern "C" void UvAnimData_Release(C*);
extern "C" void FileBuffer_Dtor(C*, int);
extern "C" void UvAnimData_Dtor(C* c, int flag){ if (c) { c->vt = D_08A2D050; UvAnimData_Release(c); FileBuffer_Dtor(c, 0); if (flag & 1) Heap_FreeOrFail(Heap_Get(3), c); } }
