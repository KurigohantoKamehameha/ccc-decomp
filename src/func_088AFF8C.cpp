/* 0x088AFF8C — matches SNC 1.2.7503.0 -O2 -Xc=cp.
 * Small wrapper or check, drafted from its instruction pattern (tools/autogen.py). */
struct S { char pad[0x34]; unsigned char v; };
extern "C" S* D_08A290D0;
extern "C" void func_088AFF8C(void){ if (D_08A290D0) { D_08A290D0->v = 1; D_08A290D0 = 0; } }
