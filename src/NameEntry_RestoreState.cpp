#include "game/name_entry_funcs.h"

struct PMF {
    int a;
    int b;
};

struct O {
    struct PMF p;
    struct PMF q;
    int c;
};

void NameEntry_RestoreState(void *sArg)
{
    O *s = (O *)sArg;
    struct PMF t = s->p;
    s->p = s->q;
    s->q = t;
    s->c = 0;
}
