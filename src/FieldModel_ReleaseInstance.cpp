#include "game/field_model_funcs.h"
#include "game/model_funcs.h"

extern "C" {
struct E {
    char p[0x230];
    unsigned char used;
    char q[0x240 - 0x231];
};

struct O {
    struct E *models;
    char p[0x494 - 4];
    int modelCount;
};

void FieldModel_ReleaseInstance(void *o, void *p)
{
    int i;
    for (i = 0; i < ((O *)o)->modelCount; i++) {
        if (&((O *)o)->models[i] != (E *)p)
            continue;
        ((O *)o)->models[i].used = 0;
        Model_FreeBoneTweens((Model *)(&((O *)o)->models[i]));
        Model_FreeMaterialTweens((Model *)(&((O *)o)->models[i]));
        break;
    }
}
}
