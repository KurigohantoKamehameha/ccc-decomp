#include "game/binder.h"

extern "C" {


Binder *Binder_Get(void);
void Binder_WaitSwitch(void);
void Binder_RequestSwitch(unsigned char flag) {
    Binder *g = Binder_Get();
    if (flag) {
        if (g->bindState != 2) {
            g->switching = 2;
            g->bindState = 0;
            g->switchState = g->usesSaved ? 2 : 1;
        }
    } else {
        if (g->bindState != 1) {
            g->switching = 1;
            g->bindState = 0;
            g->switchState = g->usesSaved ? 2 : 1;
        }
    }
    Binder_WaitSwitch();
}

}
