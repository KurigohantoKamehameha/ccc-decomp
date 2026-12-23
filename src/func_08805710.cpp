struct S1;
struct S1 { char pad0[0x94]; unsigned char f94; };
extern "C" S1 g_ScriptContext;
extern "C" void func_08805710(int p0){ g_ScriptContext.f94 = (p0 & 0xFF); }
