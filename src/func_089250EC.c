typedef struct Script { char pad0[8]; union { int *pc; char *str; }; } Script;
typedef struct Actor { char p0[0x1C]; unsigned int f1C; char p20[0x8DC - 0x20]; unsigned int *f8DC; char p8E0[0x958 - 0x8E0]; int f958; char p95C[0x1BD0 - 0x95C]; int f1BD0; } Actor;
int *Script_ReadOpOperands2(Script *s, int *pc, int **a, int **b);
Actor *Actor_FindByName(const char *);
int strlen(const char *s);
void func_0882213C(Actor *, Actor *, int, int, float);
void func_089250EC(Script *s, int on, int keep, int two)
{
    int *a;
    int *b;
    Actor *act;
    Actor *tgt;
    char *p;
    int n;
s->str = (char *)Script_ReadOpOperands2(s, s->pc, &a, &b);
    act = Actor_FindByName(s->str);
    tgt = act;
    p = s->str;
    n = strlen(p) + 1;
    s->pc = (int *)p + ((n + 3) & ~3) / 4;
    if (two) {
        tgt = Actor_FindByName(s->str);
        if (!tgt) tgt = act;
        p = s->str;
        n = strlen(p) + 1;
        s->pc = (int *)p + ((n + 3) & ~3) / 4;
    }
    if (act) {
        act->f1C |= 8;
        if (on) *act->f8DC |= 1; else *act->f8DC &= ~1;
        if (!keep) *act->f8DC &= ~4;
        func_0882213C(act, tgt, *a, *b, 0.0f);
        *act->f8DC |= 4;
        act->f1BD0 = *b;
        act->f958 = 4;
    }
}
