#include "game/uv_anim_data.h"
#include "game/funcs.h"
struct K { float f0; float f4; };

extern "C" char D_08A2D050[];
extern "C" void UvAnimData_Release(UvAnimData*);
extern "C" void FileBuffer_Dtor(UvAnimData*, int);
extern "C" void UvAnimData_Dtor(UvAnimData* c, int flag){ if (c) { c->vtable = D_08A2D050; UvAnimData_Release(c); FileBuffer_Dtor(c, 0); if (flag & 1) Heap_FreeOrFail(Heap_Get(3), c); } }
