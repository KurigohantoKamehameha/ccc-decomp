struct V3 { float x, y, z; };
struct P { int a, b; struct V3 v; float f14; float f18; };
struct O { int a, b; struct V3 f8; float f14; float f18; };
void func_089441E8(struct O *); struct P *func_089441FC(int, int, void *); void func_08944210(struct O *, int, int);
void func_08944CB8(struct O *o, int k){ func_089441E8(o); if (k) { struct P *p = func_089441FC(k, 0x1C, 0); o->f8 = p->v; o->f14 = p->f14; o->f18 = p->f18; func_08944210(o, k, 0x1C); } }
