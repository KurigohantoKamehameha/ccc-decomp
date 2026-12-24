#include "game/model.h"

extern "C" {
extern int D_089BE5A8;
extern float MaterialAnim_GetLength(void *);
extern int MaterialAnim_HasFlag(void *, int);

void Model_UpdateMaterialAnim(Model *o)
{
    float len;
    if (o->materialAnim && !o->materialPaused) {
        o->materialTime += o->materialSpeed * o->materialSpeedScale;
        len = MaterialAnim_GetLength(o->materialAnim);
        if (len < o->materialTime) {
            if (!MaterialAnim_HasFlag(o->materialAnim, D_089BE5A8))
                len = 0.0f;
            o->materialTime = len;
        }
    }
}
}
