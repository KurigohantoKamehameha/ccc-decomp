#include "game/backlog.h"
#include "game/backlog_buffer.h"
#include "game/backlog_funcs.h"

extern "C" {
void Backlog_Push(Backlog *o, int a, int b)
{
    BacklogBuffer *q = (BacklogBuffer *)o->log;
    int *d = (int *)q->lines;
    int *e = d + q->capacity;
    d[q->head] = a;
    e[q->head] = b;
    q->head++;
    q->count++;
    if (q->count > q->capacity)
        q->count = q->capacity;
    q->head &= q->capacity - 1;
    o->state = 1;
}
}
