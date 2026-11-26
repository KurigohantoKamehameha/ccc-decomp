/* 0x089744A8 — matches Sony psp-gcc 1.7.1 (GCC 3.3.3) -O2 -G0. */
struct S1;
struct S1 { char pad0[0x4]; int f4; };
extern "C" int func_0897AA30(void*);
extern "C" int func_0897C424(int, int);
extern "C" int func_089744A8(S1* p0){ if (p0->f4 != 0) { return -1; } int r0 = func_0897AA30(((char*)p0 + 4)); if (r0 != 0) { return -1; } func_0897C424(p0->f4, 0); return 0; }
