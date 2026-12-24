#include "game/effect_model.h"
#include "game/effect_model_funcs.h"
#include "game/model_funcs.h"
#include "game/motion_funcs.h"
#include "game/uv_anim_data_funcs.h"

void EffectModel_Prepare(EffectModel *effectModel)
{
    if (!(effectModel == 0)) {
        if (!(((int)effectModel->model) == 0)) {
            Model_Relocate((Model *)effectModel->model);
        }
        if (!(((int)effectModel->motion) == 0)) {
            Motion_Relocate((Motion *)effectModel->motion);
        }
        if (!(((int)effectModel->uvAnim) == 0)) {
            UvAnimData_Relocate((UvAnimData *)effectModel->uvAnim);
        }
    }
    return;
}
