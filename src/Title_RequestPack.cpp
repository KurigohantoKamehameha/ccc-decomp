struct S1;
struct S1 { char pad0[0x4]; int f4; };
extern "C" char D_08A1FB48[];
extern "C" S1 g_GameState;
extern "C" int Pak_Request(void*, int, int, int, int);
extern "C" int Flag_Set(int, int);
extern "C" int Title_RequestPack(void){ Pak_Request((&D_08A1FB48), 0, -1, 0, 0); g_GameState.f4 = 0; int r1 = Flag_Set(0x1B, 0); return r1; }
