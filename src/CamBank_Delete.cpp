#include "game/funcs.h"
struct In { void* r; };
struct O { In* f0; void* f4; };
extern "C" void Mem_FreeHeap3(void*);
extern "C" void CamBank_Delete(O* o){ if (o) { if (o->f4) Mem_FreeHeap3(o->f4); if (o->f0) { File_Free((int)(o->f0->r)); Mem_Free(o->f0); } Mem_Free(o); } }
