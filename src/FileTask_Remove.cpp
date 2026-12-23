#include "game/funcs.h"
#include "game/protos.h"
struct F { int f0; int f4; int f8; int fC; int f10; int pad14[11]; unsigned int f40; int f44; int pad48[2]; void* f50; int f54; int f58; int f5C; int f60[2]; int f68; int f6C; };
extern "C" void* g_FileTaskPool;
extern "C" void FixedPool_Return(void*, F*);
extern "C" void FileTask_Remove(F* f){ if (f) { if (!(f->f40 & 0x10) && f->f50) Heap_FreeOrFail(Heap_Get(f->f54), f->f50); f->f50 = 0; DList_Remove(f->f60); FixedPool_Return(g_FileTaskPool, f); } }
