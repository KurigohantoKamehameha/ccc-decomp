/* 0x088D5A94 — matches SNC 1.2.7503.0 -O2 -Xc=cp.
 * Small function with calls or branches, drafted by tools/translate2.py (fields named by offset). */
struct S1;
struct S1 { char pad0[0x48]; int f48; int f4C; };
extern "C" int func_088D5B08();
extern "C" int func_088E5CC8(int, int, int, int);
extern "C" int func_088D5A94(S1* p0){ func_088D5B08(); int r1 = func_088E5CC8(p0->f48, -1, 0, 0); p0->f4C = 0x3; return r1; }
