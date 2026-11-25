/* 0x08872110 — matches SNC 1.2.7503.0 -O2 -Xc=cp.
 * Small function with calls or branches, drafted by tools/translate2.py (fields named by offset). */
struct S1;
struct S1 { char pad0[0x48]; int f48; char pad4C[0xC]; int f58; int f5C; };
extern "C" int D_08A29A48;
extern "C" int func_0890F250(int, S1*);
extern "C" int func_0890F160(S1*, int);
extern "C" int func_0890F1EC(S1*, int);
extern "C" int func_08872110(S1* p0){ p0->f48 = 0; p0->f5C = 0; p0->f58 = 0x2; func_0890F250(D_08A29A48, p0); func_0890F160(p0, 0x7); int r2 = func_0890F1EC(p0, 0); return r2; }
