/* 0x08886090 — matches SNC 1.2.7503.0 -O2 -Xc=cp.
 * Small wrapper or check, drafted from its instruction pattern (tools/autogen.py). */
struct S { char pad[0x34]; unsigned char v; };
extern "C" S* D_08A28B10;
extern "C" void func_08886090(void){ if (D_08A28B10) { D_08A28B10->v = 1; D_08A28B10 = 0; } }
