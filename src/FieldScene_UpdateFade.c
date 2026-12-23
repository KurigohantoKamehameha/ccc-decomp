#include "game/field_scene.h"

int ScreenFx_IsFieldFadeDone(void);
int FieldScene_UpdateFade(struct FieldScene *o){ if (o->f1F8 <= 0) return 1; if (ScreenFx_IsFieldFadeDone()) { o->f1F8 = 0; o->f1F4 = 0; o->f1FC = 0; return 1; } return 0; }
