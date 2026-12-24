#include "game/effect_model.h"

extern "C" int Model_Relocate(int);
extern "C" int Motion_Relocate(int);
extern "C" int UvAnimData_Relocate(int);

extern "C" void EffectModel_Prepare(EffectModel *effectModel)
{
    if (!(effectModel == 0)) {
        if (!(((int)effectModel->model) == 0)) {
            Model_Relocate(((int)effectModel->model));
        }
        if (!(((int)effectModel->motion) == 0)) {
            Motion_Relocate(((int)effectModel->motion));
        }
        if (!(((int)effectModel->uvAnim) == 0)) {
            UvAnimData_Relocate(((int)effectModel->uvAnim));
        }
    }
    return;
}
