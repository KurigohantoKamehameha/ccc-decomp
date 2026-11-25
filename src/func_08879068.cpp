/* 0x08879068 — matches SNC 1.2.7503.0 -O2 -Xc=cp.
 * Small wrapper or check, drafted from its instruction pattern (tools/autogen.py). */
struct S { char pad[0x34]; unsigned char v; };
extern "C" S* D_08B64F94;
extern "C" void func_08879068(void){ if (D_08B64F94) { D_08B64F94->v = 1; D_08B64F94 = 0; } }
