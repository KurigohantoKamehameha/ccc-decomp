struct S1;
struct S1 { char pad0[0x5E8]; unsigned char f5E8; };
extern "C" S1* g_MyRoom;
extern "C" int MyRoom_IsReady(void){ if (g_MyRoom == 0) { return 0; } return g_MyRoom->f5E8; }
