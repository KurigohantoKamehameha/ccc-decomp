struct S1;
struct S1 { int f0; };
extern "C" int func_088B9CD0(int, int, int, int);
extern "C" int func_088B7160(S1* p0, int p1, int p2){ if (p1 < 0) { return 0; } int r0 = func_088B9CD0(p0->f0, p1, p2, p2); return r0; }
