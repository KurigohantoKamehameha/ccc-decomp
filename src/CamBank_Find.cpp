#include "game/cam_bank.h"
#include "game/cam_bank_funcs.h"

struct P {
    void *v;
    int key;
};

void *CamBank_Find(CamBank *camBank, int key)
{
    int i;
    if (camBank) {
        for (i = 0; i < camBank->count; i++) {
            if (((P *)camBank->items)[i].key == key)
                return ((P *)camBank->items)[i].v;
        }
    }
    return 0;
}
