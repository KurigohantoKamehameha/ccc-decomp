struct B { short f0; short f2; short f4; };
struct O { char p[0x1B8C]; struct B *f1B8C; };
int func_08826A4C(struct O *);
void func_088277A0(struct O *o, int v){ if (!o->f1B8C) return; switch (func_08826A4C(o)) { case 0: o->f1B8C->f2 = v; break; case 1: o->f1B8C->f4 = v; break; case 2: o->f1B8C->f4 = v; break; } }
