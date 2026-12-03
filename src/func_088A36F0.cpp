struct S { char pad[0x34]; unsigned char v; };
extern "C" S* g_SgDir;
extern "C" void func_088A36F0(void){ if (g_SgDir) { g_SgDir->v = 1; g_SgDir = 0; } }
