extern "C" int func_0883C448(int, int);
extern "C" int FieldEffect_UpdateDistanceFade(float, int, int);
extern "C" int FieldEffect_UpdateMode4(int x, float *p){ int b = 1; int a = func_0883C448(x, 0); if (p) b = FieldEffect_UpdateDistanceFade(*p, x, 4); return a != 0 && b != 0; }
