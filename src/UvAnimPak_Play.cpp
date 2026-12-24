#include "game/model.h"

struct E {
    int w[8];
    int id2;
};

struct T {
    int a;
    E *anims;
    int count;
};

extern "C" void Model_SetUvAnim(Model *, E *);

extern "C" int UvAnimPak_Play(void *t, Model *x, int id, float f)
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
    Model_SetUvAnim(x, e);
    return 1;
}
