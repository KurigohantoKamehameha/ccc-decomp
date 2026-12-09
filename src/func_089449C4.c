struct O { int a, b; char f8[0xC]; };
extern float D_08AEFED0;
void *func_08944534(struct O *, int, int, float); float func_08944270(struct O *, int, int); void func_08944908(struct O *, void *, int, int, void *, float);
void func_089449C4(struct O *o, int k){ void *e = func_08944534(o, k, 0x14, D_08AEFED0); float f; if (!e) return; f = func_08944270(o, k, 0x14); if (f == 0.0f) return; func_08944908(o, o->f8, k, 0x14, e, f); }
