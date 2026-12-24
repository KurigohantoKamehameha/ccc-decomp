#include "game/field_scene.h"

extern "C" void FieldScene_ClearFade(FieldScene* p0){ p0->fadeTime = 0; p0->fadeState = 0; p0->whiteFade = 0; }
