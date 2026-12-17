typedef struct E { void *a; void *b; void *c; char pC[0x164]; } E;
typedef struct P { E *list; int count; int used; } P;
void func_089545D8(E *);
int func_089546B0(E *, int, int, int, int);
static inline int Busy(E *e)
{
    if (!e) return 0;
    return e->a && e->b && e->c;
}
E *func_089557F0(P *p, int a, int b, int c, int d)
{
    int i;
    if (p->used < p->count) {
        for (i = 0; i < p->count; i++) {
            if (Busy(&p->list[i])) continue;
            func_089545D8(&p->list[i]);
            if (func_089546B0(&p->list[i], a, b, c, d)) {
                p->used++;
                return &p->list[i];
            }
        }
    }
    return 0;
}
