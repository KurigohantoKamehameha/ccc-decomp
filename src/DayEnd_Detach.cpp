struct S { char pad[0x34]; unsigned char v; };
extern "C" S* g_DayEnd;
extern "C" void DayEnd_Detach(void){ if (g_DayEnd) { g_DayEnd->v = 1; g_DayEnd = 0; } }
