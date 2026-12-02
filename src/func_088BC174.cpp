struct S1;
struct S1 { int f0; int f4; };
extern "C" int func_088BC498();
extern "C" int func_088BC20C(int, int);
extern "C" int func_088BC174(S1* p0){ int r0 = func_088BC498(); if (r0 == 0) { return 0; } int r1 = func_088BC20C(p0->f0, p0->f4); return r1; }
