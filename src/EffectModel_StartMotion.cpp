#include "game/effect_model.h"
#include "game/effect_model_funcs.h"

extern "C" int Model_ClearMotions(int);
extern "C" int Model_AddMotion(int, int);
extern "C" int Model_PlayMotion(int, int, int, int, int, float);

int EffectModel_StartMotion(EffectModel *effectModel, int arg1)
{
    Model_ClearMotions(((int)effectModel->model));
    Model_AddMotion(((int)effectModel->model), ((int)effectModel->motion));
    int r2 = Model_PlayMotion(((int)effectModel->model), 0, 0, 0x1, 0x1, 0.0f);
    return r2;
}
