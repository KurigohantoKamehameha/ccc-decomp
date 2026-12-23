#include "game/funcs.h"
#include "game/protos.h"
extern "C" void DesignData_DeletePartTable(void* p){ if (p) Mem_FreeHeap3(p); }
