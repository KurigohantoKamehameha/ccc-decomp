/* 0x088740EC — matches SNC 1.2.7503.0 -O2 -Xc=cp.
 * Straight-line function, drafted by tools/translate.py (fields named by offset). */
struct S1;
struct S1 { char pad0[0x100]; int f100; };
extern "C" int func_088740EC(S1* p0){  return (p0->f100 != 0); }
