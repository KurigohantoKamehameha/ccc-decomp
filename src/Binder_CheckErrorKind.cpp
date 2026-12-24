#include "game/binder.h"

extern "C" Binder *Binder_Get(void);

extern "C" void Binder_CheckErrorKind(void)
{
    Binder *g = Binder_Get();
    switch (g->errorKind) {
    case 0:
        break;
    case 1:
        break;
    case 2:
        break;
    case 3:
        break;
    case 4:
        break;
    }
}
