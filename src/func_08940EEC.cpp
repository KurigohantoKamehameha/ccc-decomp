extern "C" int func_08946D48(int);
extern "C" int Vfpu_Vec3Normalize(int, int);
extern "C" int Vfpu_Vec3Scale(int, int, float);
extern "C" int func_08940EEC(int p0, float x0){ func_08946D48(p0); Vfpu_Vec3Normalize(p0, p0); int r2 = Vfpu_Vec3Scale(p0, p0, x0); return r2; }
