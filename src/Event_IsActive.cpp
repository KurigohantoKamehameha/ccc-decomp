struct S1;
struct S1 { char pad0[0x94]; unsigned char f94; };
extern "C" S1 g_ScriptContext;
extern "C" unsigned char Event_IsActive(void){  return g_ScriptContext.f94; }
