/* 0x0882C544 — matches SNC 1.2.7503.0 -O2 -Xc=cp.
 * Small function with calls or branches, drafted by tools/translate2.py (fields named by offset). */
struct S1;
struct S1 { char pad0[0x54C]; float f54C; };
extern "C" int Camera_SetFov(void*);
extern "C" int func_0882C544(S1* p0, float x0){ p0->f54C = x0; int r0 = Camera_SetFov(((char*)p0 + 80)); return r0; }
