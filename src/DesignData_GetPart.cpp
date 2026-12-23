#include "game/design_data.h"

struct E48 { int w[12]; };
extern "C" E48* DesignData_GetPart(DesignData* m, int i){ if (i < m->partCount) return &((E48 *)m->parts)[i]; return 0; }
