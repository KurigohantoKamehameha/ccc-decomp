#include "game/model.h"
#include "game/effect_model.h"

extern "C" {
int sceGuGetAllStatus(void);
void sceGuSetAllStatus(int);
void sceGuDisable(int);
void sceGuEnable(int);
void sceGuDepthMask(int);
void sceGuTexOffset(float, float);
void sceGuTexFilter(int, int);
int UvAnimData_GetMatrix(int, int, float *, float);
void Model_DrawLists(Model *);

void EffectModel_Draw(EffectModel *effectModel)
{
    if (effectModel->visible) {
        Model *y = (Model *)effectModel->model;
        int st = sceGuGetAllStatus();
        float m[16];
        if (y->alpha / 255.0f == 1.0f) {
            sceGuEnable(1);
            sceGuDepthMask(0);
        }
        sceGuDisable(6);
        sceGuDisable(7);
        sceGuEnable(10);
        if (y->uvAnim) {
            if (UvAnimData_GetMatrix((int)y->uvAnim, 0, m, y->uvTime))
                sceGuTexOffset(-m[12], m[13]);
            else
                sceGuTexOffset(0.0f, 0.0f);
        } else {
            sceGuTexOffset(0.0f, 0.0f);
        }
        sceGuTexFilter(1, 1);
        Model_DrawLists(y);
        sceGuDisable(10);
        sceGuSetAllStatus(st);
        sceGuDepthMask(1);
    }
}
}
