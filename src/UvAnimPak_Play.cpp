#include "game/model.h"
#include "game/model_funcs.h"
#include "game/uv_anim_pak_funcs.h"

struct E {
    int w[8];
    int id2;
};

struct T {
    int a;
    E *anims;
    int count;
};

int UvAnimPak_Play(void *t, Model *x, int id, float f)
{
    E *e = 0;
    if ((T *)t) {
        int i;
        for (i = 0; i < ((T *)t)->count; i++) {
            E *q = &((T *)t)->anims[i];
            if (q->id2 == id) {
                e = q;
                break;
            }
        }
    }
    x->uvTime = f;
    Model_SetUvAnim(x, (int *)e);
    return 1;
}
