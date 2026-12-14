typedef struct P { char p0[8]; int n; char pC[0x3C]; unsigned int flags; char p4C[4]; void **list; } P;
typedef struct S { int f0; P *p; } S;
void func_088F07F8(void *);
void func_088FB4B8(S *, void **);
void func_088FDFA0(S *s)
{
    int i;
    if (s->p && s->p->list) {
        for (i = 0; i < s->p->n; i++) {
            void *e = s->p->list[i];
            if (e) {
                func_088F07F8(e);
                s->p->list[i] = 0;
            }
        }
        func_088FB4B8(s, s->p->list);
        s->p->list = 0;
        s->p->flags &= ~4;
    }
}
