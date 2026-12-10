struct V3 { float x, y, z; };
struct O { int a, b; struct V3 f8; struct V3 f14; };
extern float D_08AEFED0;
char *func_08944534(struct O *, int, int, float); float func_08944270(struct O *, int, int); void func_08944D48(struct O *, void *, int, int, void *, float); void func_089986F8(struct V3 *, void *, void *, float);
void func_08944E04(struct O *o, int k){ char *e = func_08944534(o, k, 0x1C, D_08AEFED0); float f; if (!e) return; f = func_08944270(o, k, 0x1C); if (f == 0.0f) return; func_08944D48(o, &o->f8, k, 0x1C, e, f); func_089986F8(&o->f14, e + 0x14, e + 0x30, f); }
