/* 0x089747E0 — matches Sony psp-gcc 1.7.1 (GCC 3.3.3) -O2 -G0. */
struct S1;
struct S1 { char pad0[0x170]; int f170; char pad174[0x24]; int f198; };
extern "C" char D_08A224F8[1];
extern "C" int func_08983ED4(int);
extern "C" int criCheap_Free(int, int);
extern "C" int func_089848EC(int, void*);
extern "C" int func_089853A4(int, int);
extern "C" int func_089747E0(S1* p0, int p1){ int r0 = func_08983ED4(p0->f170); if (r0 != 0) { int r1 = criCheap_Free(p0->f170, p1); return r1; } if (!(p0->f198 == 0)) { int r3 = func_089853A4(p0->f198, p1); return r3; } int r2 = func_089848EC(0, (&D_08A224F8)); return r2; }
