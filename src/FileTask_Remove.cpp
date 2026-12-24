#include "game/funcs.h"
#include "game/protos.h"
struct F { char name[0x40]; unsigned int flags; int state; long long size; void* data; int heap; int create; int release; int link[3]; };
extern "C" void* g_FileTaskPool;
extern "C" void FixedPool_Return(void*, F*);
extern "C" void FileTask_Remove(F* f){ if (f) { if (!(f->flags & 0x10) && f->data) Heap_FreeOrFail(Heap_Get(f->heap), f->data); f->data = 0; DList_Remove(f->link); FixedPool_Return(g_FileTaskPool, f); } }
