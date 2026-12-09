struct P { int a, b; float f8; };
struct O { int a, b; float f8; float fC; };
void func_089441E8(struct O *); struct P *func_089441FC(int, int, void *); float func_08946CBC(void); float func_08956130(int); void func_08944210(struct O *, int, int);
void func_0894558C(struct O *o, int k){ func_089441E8(o); if (k) { struct P *p = func_089441FC(k, 0xC, 0); float f = func_08946CBC(); float v = 1.0f - f * func_08956130(k); o->f8 = v; o->fC = p->f8 * v; func_08944210(o, k, 0xC); } }
