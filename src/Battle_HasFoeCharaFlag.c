struct X { int a; int flags; };
struct Y { char p[0x18]; int kind; };
struct Sub { int a; struct Y *foe; };
struct O { char p[0xF4]; struct Sub units; };
struct X *CharaFlag_Find(int);
int Battle_HasFoeCharaFlag(struct O *o)
{
    struct Sub *s = &o->units;
    struct X *x;
    if (!s->foe) return 0;
    x = CharaFlag_Find(s->foe->kind);
    if (!x) return 0;
    if (x->flags & 1) return 1;
    return 0;
}
