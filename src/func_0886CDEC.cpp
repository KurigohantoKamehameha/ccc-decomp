struct S1;
struct S1 { int f0; };
extern "C" int func_08827C64(int, int);
extern "C" int func_08826C34(int, int);
extern "C" int func_08827D6C(int, int, int);
extern "C" int func_0886CDEC(S1* p0){ int r0 = func_08827C64(p0->f0, 0); func_08826C34(p0->f0, r0); int r2 = func_08827D6C(p0->f0, 0, 0); return r2; }
