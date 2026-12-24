struct S1;
struct S1 { char pad0[0x54]; int f54; };
extern "C" S1* g_Title;
extern "C" int Title_IsDone(void){ if (g_Title == 0) { return 0; } return (g_Title->f54 & 0x1); }
