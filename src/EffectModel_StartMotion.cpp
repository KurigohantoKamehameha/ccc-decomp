#include "game/effect_model.h"

extern "C" int Model_ClearMotions(int);
extern "C" int Model_AddMotion(int, int);
extern "C" int Model_PlayMotion(int, int, int, int, int, float);

extern "C" int EffectModel_StartMotion(EffectModel *p0)
{
    Model_ClearMotions(((int)p0->model));
    Model_AddMotion(((int)p0->model), ((int)p0->motion));
    int r2 = Model_PlayMotion(((int)p0->model), 0, 0, 0x1, 0x1, 0.0f);
    return r2;
}
