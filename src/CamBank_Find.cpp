#include "game/cam_bank.h"

struct P {
    void *v;
    int key;
};

extern "C" void *CamBank_Find(CamBank *m, int key)
{
    int i;
    if (m) {
        for (i = 0; i < m->count; i++) {
            if (((P *)m->items)[i].key == key)
                return ((P *)m->items)[i].v;
        }
    }
    return 0;
}
