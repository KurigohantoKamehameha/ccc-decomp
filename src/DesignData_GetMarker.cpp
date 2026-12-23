#include "game/design_data.h"

struct E96 { int pad[10]; int f28; int f2C; int pad30[8]; int f50; int pad54[3]; };

extern "C" E96* DesignData_GetMarker(DesignData* m, int i){ if (i < m->markerCount) return &((E96 *)m->markers)[i]; return 0; }
