struct O { int a, b; float f8; float fC; };
extern float D_08AEFED4;
void *func_08944534(struct O *, int, int, float); float func_08944270(struct O *, int, int); void func_08945624(struct O *, float *, int, int, void *, float);
void func_089456E0(struct O *o, int k){ void *e = func_08944534(o, k, 0xC, D_08AEFED4); float f; if (!e) return; f = func_08944270(o, k, 0xC); if (f == 0.0f) return; func_08945624(o, &o->fC, k, 0xC, e, f); o->fC *= o->f8; }
