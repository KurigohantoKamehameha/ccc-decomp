/* 0x08887078 — matches SNC 1.2.7503.0 -O2 -Xc=cp.
 * Small wrapper or check, drafted from its instruction pattern (tools/autogen.py). */
struct S { char pad[0x34]; unsigned char v; };
extern "C" S* D_08A28B28;
extern "C" void func_08887078(void){ if (D_08A28B28) { D_08A28B28->v = 1; D_08A28B28 = 0; } }
