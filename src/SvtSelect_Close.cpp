struct S { char pad[0x34]; unsigned char v; };
extern "C" S* g_SvtSelect;
extern "C" void SvtSelect_Close(void){ if (g_SvtSelect) { g_SvtSelect->v = 1; g_SvtSelect = 0; } }
