/* 0x08913E1C — matches SNC 1.2.7503.0 -O2 -Xc=cp.
 * Cancels the active dialog task D_08A29AA8 (marks it aborted) and clears it. */
struct T { char pad[0x34]; unsigned char b34; };
extern "C" T* D_08A29AA8;
extern "C" void func_08913E1C(void){ if (D_08A29AA8) D_08A29AA8->b34 = 1; D_08A29AA8 = 0; }
