/* 0x088C9E4C — matches SNC 1.2.7503.0 -O2 -Xc=cp.
 * Small wrapper or check, drafted from its instruction pattern (tools/autogen.py). */
struct S { char pad[0x34]; unsigned char v; };
extern "C" S* D_08A294C8;
extern "C" void func_088C9E4C(void){ if (D_08A294C8) { D_08A294C8->v = 1; D_08A294C8 = 0; } }
