struct S { char pad[0x34]; unsigned char v; };
extern "C" S* g_SgDir;
extern "C" void SgDir_Close(void){ if (g_SgDir) { g_SgDir->v = 1; g_SgDir = 0; } }
