#include "game/field_scene.h"

struct FieldScene *Field_Get(void); void TexBank_SetUseEdram(int); void ScreenFx_StartFieldFade(unsigned int, unsigned int, int);
void Field_ChangeArea(int a){ struct FieldScene *f = Field_Get(); if (!f) return; f->areaId = a; if (a == 0x20 || a == 0x21) TexBank_SetUseEdram(0); else TexBank_SetUseEdram(1); if (f->fadeState > 0) { if (!f->whiteFade) ScreenFx_StartFieldFade(0, 0xFF000000, f->fadeState); else ScreenFx_StartFieldFade(0xFFFFFF, 0xFFFFFFFF, f->fadeState); f->f4C = 13; } else f->f4C = 8; }
