struct S { char pad[0x34]; unsigned char v; };
extern "C" S* g_InfoMatPop;
extern "C" void InfoMatPop_Close(void){ if (g_InfoMatPop) { g_InfoMatPop->v = 1; g_InfoMatPop = 0; } }
