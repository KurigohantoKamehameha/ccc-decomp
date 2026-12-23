typedef struct E { void *a; void *b; void *c; char pC[0x164]; } E;
typedef struct P { E *list; int count; int used; } P;
void Effect_Init(E *);
int Effect_Setup(E *, int, int, int, int);
static inline int Busy(E *e)
{
    if (!e) return 0;
    return e->a && e->b && e->c;
}
E *EffectList_New(P *p, int a, int b, int c, int d)
{
    int i;
    if (p->used < p->count) {
        for (i = 0; i < p->count; i++) {
            if (Busy(&p->list[i])) continue;
            Effect_Init(&p->list[i]);
            if (Effect_Setup(&p->list[i], a, b, c, d)) {
                p->used++;
                return &p->list[i];
            }
        }
    }
    return 0;
}
