#include "game/design_data.h"

struct E32 { int w[7]; short h1C; short h1E; };
extern "C" int DesignData_GetModelInstances(DesignData* m, int i){ if (i < m->modelCount) return ((E32 *)m->models)[i].h1C; return 0; }
