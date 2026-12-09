struct O { int a; char b0 : 2; char b2 : 1; char p[3]; float f8; float fC; };
extern float D_08AEFED4;
char *func_08944534(struct O *, int, int, float); float func_08944270(struct O *, int, int); void func_089986F8(float *, void *, void *, float);
void func_089450DC(struct O *o, int k){ char *e = func_08944534(o, k, 0x10, D_08AEFED4); float f; if (!e) return; f = func_08944270(o, k, 0x10); if (f == 0.0f) return; func_089986F8(&o->f8, e + 8, e + 0x18, f); o->b2 = o->f8 != 0.0f || o->fC != 0.0f; }
