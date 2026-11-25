/* 0x0883CD00 — matches SNC 1.2.7503.0 -O2 -Xc=cp.
 * Small wrapper or check, drafted from its instruction pattern (tools/autogen.py). */
extern "C" void* D_08A28468;
extern "C" int func_0883D83C(void*);
extern "C" int func_0883CD00(void){ if (D_08A28468) return func_0883D83C(D_08A28468); return -1; }
