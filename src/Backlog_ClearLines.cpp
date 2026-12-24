#include "game/backlog.h"
#include "game/backlog_funcs.h"

struct EE {
    int a;
    int b;
    int c;
};

void Backlog_ClearLines(Backlog *s)
{
    struct EE *e = ((struct EE *)s->log);
    if (e) {
        e->a = 0;
        e->c = 0;
    }
    s->state = 0;
    s->lastLineKind = -1;
}
