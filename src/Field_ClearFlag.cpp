#include "game/field_scene.h"

extern "C" FieldScene* Field_Get();
extern "C" void Field_ClearFlag(int p0){ FieldScene* r0 = Field_Get(); if (r0 == 0) { return; } r0->f48 = (r0->f48 & (~p0)); return; }
