extern "C" int func_0883C25C(int, int);
extern "C" int FieldEffect_UpdateDistanceFade(float, int, int);
extern "C" int FieldEffect_UpdateMode3(int x, float *p){ int b = 1; int a = func_0883C25C(x, 0); if (p) b = FieldEffect_UpdateDistanceFade(*p, x, 3); return a != 0 && b != 0; }
