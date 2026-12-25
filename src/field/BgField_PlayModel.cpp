#include "game/bg_field_model.h"
#include "game/bg_field.h"
#include "game/bg_field_funcs.h"
#include "game/model_funcs.h"

extern "C" float Motion_GetLength(int);
#define MIN(a, b) ((a) <= (b) ? (a) : (b))

void BgField_PlayModel(BgField *bgField, int i, bool on)
{
    BgFieldModel *e = &((BgFieldModel *)bgField->models)[i];
    if (e == 0 || !(e->flags & 1))
        return;
    if (((int)e->model.motion) != 0) {
        e->model.frame = MIN(Motion_GetLength(((int)e->model.motion)), 0.0f);
        if (on) {
            e->model.speedScale = 0.0f;
        } else {
            float one = 1.0f;
            e->model.speedScale = one;
        }
        Model_Update(&e->model);
    }
    e->model.motionPaused = on & 0xFF;
}
