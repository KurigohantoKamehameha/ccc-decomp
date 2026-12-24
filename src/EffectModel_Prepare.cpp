#include "game/effect_model.h"

extern "C" int Model_Relocate(int);
extern "C" int Motion_Relocate(int);
extern "C" int UvAnimData_Relocate(int);

extern "C" void EffectModel_Prepare(EffectModel *p0)
{
    if (!(p0 == 0)) {
        if (!(((int)p0->model) == 0)) {
            Model_Relocate(((int)p0->model));
        }
        if (!(((int)p0->motion) == 0)) {
            Motion_Relocate(((int)p0->motion));
        }
        if (!(((int)p0->uvAnim) == 0)) {
            UvAnimData_Relocate(((int)p0->uvAnim));
        }
    }
    return;
}
