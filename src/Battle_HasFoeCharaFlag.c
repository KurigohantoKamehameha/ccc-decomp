struct X { int a; int f4; };
struct Y { char p[0x18]; int f18; };
struct Sub { int a; struct Y *f4; };
struct O { char p[0xF4]; struct Sub units; };
struct X *CharaFlag_Find(int);
int Battle_HasFoeCharaFlag(struct O *o)
{
    struct Sub *s = &o->units;
    struct X *x;
    if (!s->f4) return 0;
    x = CharaFlag_Find(s->f4->f18);
    if (!x) return 0;
    if (x->f4 & 1) return 1;
    return 0;
}
