struct M { char pad[0x34]; unsigned char b; };
struct G2 { int a; unsigned f; };
extern "C" struct M *D_08B64F78;
extern "C" struct G2 g_GameState;
extern "C" void func_088732F0(void){ if (D_08B64F78) { D_08B64F78->b = 1; D_08B64F78 = 0; g_GameState.f &= ~0x100000; } }
