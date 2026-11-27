/* 0x088732F0 — matches SNC 1.2.7503.0 -O2 -Xc=cp. */
struct M { char pad[0x34]; unsigned char b; };
struct G2 { int a; unsigned f; };
extern "C" struct M *D_08B64F78;
extern "C" struct G2 D_08B5D228;
extern "C" void func_088732F0(void){ if (D_08B64F78) { D_08B64F78->b = 1; D_08B64F78 = 0; D_08B5D228.f &= ~0x100000; } }
