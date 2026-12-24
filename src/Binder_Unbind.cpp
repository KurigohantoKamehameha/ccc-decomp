#include "game/binder.h"

extern "C" Binder *Binder_Get(void);
extern "C" int criFsBinder_Unbind(int);

extern "C" int Binder_Unbind(void)
{
    Binder *g = Binder_Get();
    int r = 0;
    if (g->bindId) {
        r = criFsBinder_Unbind(g->bindId);
        if (!r) {
            g->bindId = 0;
            g->bindState = 0;
            g->usesSaved = 0;
        }
    }
    return r;
}
