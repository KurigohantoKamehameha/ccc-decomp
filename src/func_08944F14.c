struct E { char p[8]; unsigned short f8; char q[2]; float fC; char r[8]; unsigned short f18; char s[2]; float f1C; };
struct O { int a, b; float f8; short fC; };
extern float D_08AEFED0;
struct E *func_08944534(struct O *, int, int, float); float func_08944270(struct O *, int, int);
void func_08944F14(struct O *o, int k){ struct E *e = func_08944534(o, k, 0x10, D_08AEFED0); float f; if (!e) return; f = func_08944270(o, k, 0x10); if (f == 0.0f) return; { float lo = e->f8; o->fC = (short)(((float)e->f18 - lo) * f + lo); } { float lo2 = e->fC; o->f8 = (e->f1C - lo2) * f + lo2; } }
