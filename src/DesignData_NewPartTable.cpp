#include "game/funcs.h"
#include "game/design_data.h"
extern "C" void* DesignData_NewPartTable(DesignData* m){ if (m) return Mem_NewArray(m->partCount * 4); return 0; }
