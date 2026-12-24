#include "game/backlog.h"
#include "game/backlog_buffer.h"

void Backlog_Push(Backlog *o, int a, int b)
{
    BacklogBuffer *q = o->log;
    int *d = q->lines;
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
