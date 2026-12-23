#include "game/backlog.h"

typedef struct Q { int head; int cap; int count; int pad[2]; int data[1]; } Q;

void Backlog_Push(Backlog *o, int a, int b)
{
    Q *q = o->log;
    int *d = q->data;
    int *e = d + q->cap;
    d[q->head] = a;
    e[q->head] = b;
    q->head++;
    q->count++;
    if (q->count > q->cap) q->count = q->cap;
    q->head &= q->cap - 1;
    o->state = 1;
}
