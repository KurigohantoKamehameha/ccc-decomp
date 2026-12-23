struct S { char pad[0x34]; unsigned char v; };
extern "C" S* g_MyRoom;
extern "C" void MyRoom_Detach(void){ if (g_MyRoom) { g_MyRoom->v = 1; g_MyRoom = 0; } }
