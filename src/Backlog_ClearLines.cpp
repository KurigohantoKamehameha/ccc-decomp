#include "game/backlog.h"

struct EE {
    int a;
    int b;
    int c;
};

extern "C" void Backlog_ClearLines(struct Backlog *s)
{
    struct EE *e = ((struct EE *)s->log);
    if (e) {
        e->a = 0;
        e->c = 0;
    }
    s->state = 0;
    s->lastLineKind = -1;
}
