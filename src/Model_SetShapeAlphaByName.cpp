#include "game/model.h"

extern "C" int Model_FindShape(Model*, int);
extern "C" void Model_SetShapeAlpha(Model*, int, unsigned char);
extern "C" void Model_SetShapeAlphaByName(Model* o, int id, unsigned char v){ Model_SetShapeAlpha(o, Model_FindShape(o, id), v); }
