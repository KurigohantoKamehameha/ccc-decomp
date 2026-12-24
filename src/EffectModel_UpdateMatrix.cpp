#include "game/vec.h"
#include "game/effect_model.h"
#include "game/effect_model_funcs.h"
#include "game/mat4_funcs.h"
#include "game/model_funcs.h"
#include "game/vfpu_funcs.h"

extern "C" {
struct P {
    unsigned int f0;
    int data;
    char p8[8];
    char translation[0x30];
    char world[0x200];
    struct Mat4 rotation;
    float scaleX, scaleY, scaleZ;
};

void EffectModel_UpdateMatrix(EffectModel *effectModel)
{
    struct P *p;
    struct Mat4 m;
    if (!effectModel)
        return;
    p = (P *)effectModel->model;
    if (!p->data)
        return;
    Vfpu_Mat4Identity(&m);
    Mat4_ScaleRow0(&m, &m, p->scaleX);
    Mat4_ScaleRow1(&m, &m, p->scaleY);
    Mat4_ScaleRow2(&m, &m, p->scaleZ);
    Vfpu_Mat4Mul(&m, &p->rotation, &m);
    m.m[12] = 0;
    m.m[13] = 0;
    m.m[14] = 0;
    m.m[15] = 1.0f;
    Vfpu_Mat4Translate(p->world, &m, p->translation);
    Model_UpdateTweens((Model *)p);
    Model_UpdateAnims((Model *)p);
}
}
