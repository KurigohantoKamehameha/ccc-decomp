#include "game/effect_model.h"
#include "game/effect_model_funcs.h"

extern "C" int Model_ClearMotions(int);
extern "C" int Model_AddMotion(int, int);
extern "C" int Model_PlayMotion(int, int, int, int, int, float);

void EffectModel_StartMotion(EffectModel *effectModel, int arg1)
{
    Model_ClearMotions(((int)effectModel->model));
    Model_AddMotion(((int)effectModel->model), ((int)effectModel->motion));
    Model_PlayMotion(((int)effectModel->model), 0, 0, 0x1, 0x1, 0.0f);
}
