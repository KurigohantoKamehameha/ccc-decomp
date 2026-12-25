#include "game/bg_field_model.h"
#include "game/bg_field.h"
#include "game/bg_field_funcs.h"
#include "game/model_funcs.h"
#include "game/motion_funcs.h"

#define MIN(a, b) ((a) <= (b) ? (a) : (b))

void BgField_PlayModel(BgField *bgField, int index, bool on)
{
    BgFieldModel *model = &((BgFieldModel *)bgField->models)[index];
    if (model == 0 || !(model->flags & 1))
        return;
    if (((int)model->model.motion) != 0) {
        model->model.frame = MIN(Motion_GetLength((Motion *)((int)model->model.motion)), 0.0f);
        if (on) {
            model->model.speedScale = 0.0f;
        } else {
            float one = 1.0f;
            model->model.speedScale = one;
        }
        Model_Update(&model->model);
    }
    model->model.motionPaused = on & 0xFF;
}
