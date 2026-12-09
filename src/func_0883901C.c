struct Sub { int a; int f4; };
struct O { char p[0xF4]; struct Sub fF4; char q[0x32C - 0xFC]; int f32C; char r[0x3E0 - 0x330]; int f3E0; };
int func_088423E0(int); int func_0884F118(struct O *, void *); void func_08857ABC(int, void *, void *); int func_088384D8(struct O *); void func_088384FC(struct O *);
int func_0883901C(struct O *o){ struct Sub *s = &o->fF4; int r = 0; if (func_088423E0(s->f4) && !func_0884F118(o, 0)) { func_08857ABC(o->f3E0, 0, 0); if (func_088384D8(o)) { o->f32C |= 0x20; func_088384FC(o); } else { o->f32C &= ~0x100; o->f32C |= 1; } } return r; }
