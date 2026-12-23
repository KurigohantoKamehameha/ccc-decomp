#include "game/binder.h"

extern "C" {


Binder *Binder_Get(void);
void Binder_WaitSwitch(void);
void Binder_RequestSwitch(unsigned char flag) {
    Binder *g = Binder_Get();
    if (flag) {
        if (g->f14 != 2) {
            g->switching = 2;
            g->f14 = 0;
            g->f1C = g->f20 ? 2 : 1;
        }
    } else {
        if (g->f14 != 1) {
            g->switching = 1;
            g->f14 = 0;
            g->f1C = g->f20 ? 2 : 1;
        }
    }
    Binder_WaitSwitch();
}

}
