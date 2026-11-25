/* 0x088C5C08 — matches SNC 1.2.7503.0 -O2 -Xc=cp.
 * Small function with calls or branches, drafted by tools/translate2.py (fields named by offset). */
struct S1;
struct S1 { char pad0[0x4]; int f4; int f8; };
extern "C" unsigned char D_08A29450;
extern "C" int func_08988760(int, int, int, int, int, int);
extern "C" int func_0890C958(int);
extern "C" int func_088C5C64();
extern "C" int func_088C5C08(S1* p0){ if (!(p0->f4 == 0)) { func_08988760(p0->f4, -1, 0x30, 0, 0x1, 0); p0->f4 = 0; } func_0890C958(p0->f8); int r2 = func_088C5C64(); D_08A29450 = 0; return r2; }
