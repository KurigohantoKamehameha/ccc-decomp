/* 0x08822284 — matches SNC 1.2.7503.0 -O2 -Xc=cp.
 * Small function with calls or branches, drafted by tools/translate2.py (fields named by offset). */
extern "C" int func_08820C04(int);
extern "C" int func_089681BC();
extern "C" int func_0895BB6C(int);
extern "C" int func_0895BB44(int);
extern "C" int func_0882B3FC(int, int);
extern "C" void func_08822284(void){ int r0 = func_08820C04(0); if (!(r0 == 0)) { int r1 = func_089681BC(); if (!(r1 == 0)) { func_0895BB6C(0); func_0895BB44(0); } func_0882B3FC(r0, 0x1); } return; }
