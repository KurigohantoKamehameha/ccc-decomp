#include "game/bg_field.h"
#include "game/bg_field_model.h"
#include "game/bg_field_funcs.h"
#include "game/motion_funcs.h"
extern "C" {
void BgField_SetModelFrame(BgField *bgField, int idx, int val)
{
    BgFieldModel *e = &((BgFieldModel *)bgField->models)[idx];
    if (e != 0 && (e->flags & 1)) {
        float f = (float)val;
        if (f >= Motion_GetLength((Motion *)e->model.motion)) {
            f = Motion_GetLength((Motion *)e->model.motion);
        }
        e->model.frame = f;
    }
}
}
