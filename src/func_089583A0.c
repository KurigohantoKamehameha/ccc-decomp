typedef struct Q { int head; int cap; int count; int pad[2]; int data[1]; } Q;
typedef struct O { char pad[0xE0]; Q *q; int fE4; int dirty; } O;
void func_089583A0(O *o, int a, int b)
{
    Q *q = o->q;
    int *d = q->data;
    int *e = d + q->cap;
    d[q->head] = a;
    e[q->head] = b;
    q->head++;
    q->count++;
    if (q->count > q->cap) q->count = q->cap;
    q->head &= q->cap - 1;
    o->dirty = 1;
}
