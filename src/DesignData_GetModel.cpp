#include "game/design_data.h"

struct E32 { int w[7]; short h1C; short h1E; };
extern "C" E32* DesignData_GetModel(DesignData* m, int i){ if (i < m->modelCount) return &((E32 *)m->models)[i]; return 0; }
