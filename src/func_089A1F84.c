typedef struct Slot { void *p; int v; } Slot;
typedef struct Tbl { Slot *s; unsigned int n; } Tbl;
extern void func_088E1B68(void *);
void func_089A1F84(Tbl *t, unsigned int i)
{
    if (t->s && i < t->n && t->s[i].p) {
        func_088E1B68(t->s[i].p);
        t->s[i].p = 0;
        t->s[i].v = 0;
    }
}
