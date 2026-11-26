/* 0x089773E0 — matches Sony psp-gcc 1.7.1 (GCC 3.3.3) -O2 -G0. */
struct S1;
struct S1 { int f0; };
extern "C" int criCs_Enter(int);
extern "C" int func_08977428(S1*);
extern "C" int criCs_Leave(int);
extern "C" int func_089773E0(S1* p0){ criCs_Enter(p0->f0); int r1 = func_08977428(p0); criCs_Leave(p0->f0); return r1; }
