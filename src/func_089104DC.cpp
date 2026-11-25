/* 0x089104DC — matches SNC 1.2.7503.0 -O2 -Xc=cp.
 * Marks slot i dirty and clears its counter, if the slot is in use. */
extern "C" unsigned char D_08ADFB72[];
extern "C" int D_08ADFB88[];
extern "C" int func_08910440(int);
extern "C" void func_089104DC(int i){ if (func_08910440(i)) { D_08ADFB72[i] = 1; D_08ADFB88[i] = 0; } }
