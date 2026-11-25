/* 0x0887541C — matches SNC 1.2.7503.0 -O2 -Xc=cp.
 * Small wrapper or check, drafted from its instruction pattern (tools/autogen.py). */
struct S { char pad[0x34]; unsigned char v; };
extern "C" S* D_08B64F80;
extern "C" void func_0887541C(void){ if (D_08B64F80) { D_08B64F80->v = 1; D_08B64F80 = 0; } }
