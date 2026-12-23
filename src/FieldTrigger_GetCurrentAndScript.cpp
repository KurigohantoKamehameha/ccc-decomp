struct S1;
struct S1 { int f0; };
extern "C" int g_TriggerLeaveScript;
extern "C" int g_TriggerCurrent;
extern "C" int FieldTrigger_GetCurrentAndScript(S1* p0){ if (!(p0 == 0)) { p0->f0 = g_TriggerLeaveScript; } return g_TriggerCurrent; }
