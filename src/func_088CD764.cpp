/* 0x088CD764 — matches SNC 1.2.7503.0 -O2 -Xc=cp.
 * Small wrapper or check, drafted from its instruction pattern (tools/autogen.py). */
struct S { char pad[0x34]; unsigned char v; };
extern "C" S* D_08B65650;
extern "C" void func_088CD764(void){ if (D_08B65650) { D_08B65650->v = 1; D_08B65650 = 0; } }
