/* 0x089545D8 — matches SNC 1.2.7503.0 -O2 -Xc=cp.
 * Function with calls or branches, drafted by tools/translate2.py (fields named by offset). */
struct S1;
struct S1 { char pad0[0xF8]; int fF8; int fFC; int f100; };
extern "C" int func_08953F14();
extern "C" int func_08954330(S1*);
extern "C" int func_089543FC(S1*);
extern "C" int func_0893F8C0();
extern "C" int func_089545D8(S1* p0){ func_08953F14(); func_08954330(p0); func_089543FC(p0); int r3 = func_0893F8C0(); p0->fF8 = r3; int r4 = func_0893F8C0(); p0->fFC = r4; int r5 = func_0893F8C0(); p0->f100 = r5; return r5; }
