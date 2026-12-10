struct O { int a; char b0 : 2; char b2 : 1; char p[3]; float f8; float fC; float f10; };
extern float D_08AEFED4;
char *func_08944534(struct O *, int, int, float); float func_08944270(struct O *, int, int); void func_0894660C(struct O *, float *, int, int, void *, float);
void func_089466C8(struct O *o, int k){ char *e = func_08944534(o, k, 0x14, D_08AEFED4); float f; if (!e) return; f = func_08944270(o, k, 0x14); if (f == 0.0f) return; func_0894660C(o, &o->f8, k, 0x14, e, f); o->b2 = o->f8 != 0.0f || o->fC != 0.0f || o->f10 != 0.0f; }
