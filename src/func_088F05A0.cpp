/* 0x088F05A0 — matches SNC 1.2.7503.0 -O2 CPP. */
struct S1;
struct S1 { int f0; int f4; int f8; int fC; };
extern "C" char func_088F0594[];
extern "C" S1* func_088F0454(void*);
extern "C" int func_08988594(int, int, int, void*);
extern "C" int func_088F0388(int, int);
extern "C" void* func_088F05A0(int p0, int p1){ int l0; S1* r0 = func_088F0454((&l0)); if (r0 == 0) { return 0; } int r1 = func_08988594(0, p1, 0x18, (&func_088F0594)); r0->f8 = r1; r0->f0 = p0; r0->f4 = p1; r0->fC = 0; func_088F0388(p0, l0); return r0; }
