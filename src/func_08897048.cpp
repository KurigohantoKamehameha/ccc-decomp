/* 0x08897048 — matches SNC 1.2.7503.0 -O2 -Xc=cp.
 * Small wrapper or check, drafted from its instruction pattern (tools/autogen.py). */
struct S { char pad[0x34]; unsigned char v; };
extern "C" S* D_08B65500;
extern "C" void func_08897048(void){ if (D_08B65500) { D_08B65500->v = 1; D_08B65500 = 0; } }
