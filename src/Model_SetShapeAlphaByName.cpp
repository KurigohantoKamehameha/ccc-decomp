#include "game/model.h"

struct E60 { int w[11]; int f2C; int w2[3]; };
struct Sk { int a[5]; E60* f14; };
struct E24 { int a, b, c; void* fC; int d, e; };

extern "C" int Model_FindShape(Model*, int);
extern "C" void Model_SetShapeAlpha(Model*, int, unsigned char);
extern "C" void Model_SetShapeAlphaByName(Model* o, int id, unsigned char v){ Model_SetShapeAlpha(o, Model_FindShape(o, id), v); }
