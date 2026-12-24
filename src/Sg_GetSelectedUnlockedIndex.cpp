#include "game/sg.h"

struct K {
    int k;
};

extern "C" int Sg_IsUnlocked(Sg *, int);

extern "C" int Sg_GetSelectedUnlockedIndex(Sg *sg)
{
    K *p = ((K *)&sg->params);
    unsigned k = p->k;
    if ((int)k < 0)
        return 9;
    unsigned n = 0;
    for (int i = 0; i < 9; i++) {
        if (Sg_IsUnlocked(sg, i)) {
            if (n == k)
                return i;
            n++;
        }
    }
    return 9;
}
