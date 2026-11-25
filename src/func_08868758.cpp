/* 0x08868758 — matches SNC 1.2.7503.0 -O2 -Xc=cp.
 * Small function with calls or branches, drafted by tools/translate2.py (result-variable form). */
extern "C" int D_08A27468;
extern "C" int func_08866618();
extern "C" int func_088F2B38(void*, float);
extern "C" int func_08868758(float x0){ int ret = 0x0; int r0 = func_08866618(); if (!(r0 == 0)) { func_088F2B38(((char*)D_08A27468 + 80), x0); } return ret; }
