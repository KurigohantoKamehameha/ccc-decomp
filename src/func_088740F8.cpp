/* 0x088740F8 — matches SNC 1.2.7503.0 -O2 -Xc=cp.
 * Small function with calls or branches, drafted by tools/translate2.py (fields named by offset). */
struct S1;
struct S1 { char pad0[0x100]; int f100; };
extern "C" int func_088B69F4(void*);
extern "C" int func_088740F8(S1* p0){ int r0 = func_088B69F4(((char*)p0 + 16)); p0->f100 = 0; return r0; }
