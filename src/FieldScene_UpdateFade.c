#include "game/field_scene.h"

int ScreenFx_IsFieldFadeDone(void);
int FieldScene_UpdateFade(struct FieldScene *o){ if (o->fadeTime <= 0) return 1; if (ScreenFx_IsFieldFadeDone()) { o->fadeTime = 0; o->fadeState = 0; o->whiteFade = 0; return 1; } return 0; }
