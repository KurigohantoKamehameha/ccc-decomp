#include "game/field_scene.h"

extern "C" FieldScene* Field_Get();
extern "C" int func_08968A68(void){ int ret; FieldScene* r0 = Field_Get(); if (r0 != 0) { ret = r0->f200; } else { ret = 0x0; } return ret; }
