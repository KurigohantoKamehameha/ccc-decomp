#include "game/model.h"
#include "game/model_data.h"
struct E16 { int a, b, c; unsigned char bC; char pad[3]; };
extern "C" void Model_SetShapeAlpha(Model* o, int i, unsigned char v){ if (((ModelData *)o->data) && ((E16 *)o->materials) && i >= 0 && i < ((ModelData *)o->data)->shapeCount) ((E16 *)o->materials)[i].bC = v; }
