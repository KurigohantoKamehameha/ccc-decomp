#include "game/design_data.h"

struct E32 { int w[7]; short h1C; short h1E; };
struct E48 { int w[12]; };
struct E96 { int pad[10]; int f28; int f2C; int pad30[8]; int f50; int pad54[3]; };

extern "C" int DesignData_GetModelCount(DesignData* m){ if (m) return m->modelCount; return 0; }
