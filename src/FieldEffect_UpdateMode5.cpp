extern "C" int func_0883C514(int, int);
extern "C" int FieldEffect_UpdateDistanceFade(float, int, int);
extern "C" int FieldEffect_UpdateMode5(int x, float *p){ int b = 1; int a = func_0883C514(x, 0); if (p) b = FieldEffect_UpdateDistanceFade(*p, x, 5); return a != 0 && b != 0; }
