struct B { short f0; short f2; };
struct O { char p[0x1B8C]; struct B *f1B8C; };
int func_08826A4C(struct O *);
int func_0882771C(struct O *o){ int r = 0x22; if (o->f1B8C) { switch (func_08826A4C(o)) { case 0: r = 0x1F; break; case 1: r = o->f1B8C->f2; break; case 2: r = o->f1B8C->f2; break; } } return r; }
