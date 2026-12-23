struct S1;
struct S2;
struct S1 { char pad0[0xCD2]; short fCD2; short fCD4; };
struct S2 { char pad0[0x4]; int f4; };
extern "C" S1 g_Save;
extern "C" S2 g_GameState;
extern "C" int Actor_FindByKind(int, S1*);
extern "C" int Master_ClearEquip(int, int, int);
extern "C" void Equip_ClearSlot1(void){ g_Save.fCD2 = -1; g_Save.fCD4 = -1; int r0 = Actor_FindByKind(0, (&g_Save)); if (r0 == 0) { return; } Master_ClearEquip(r0, 0x1, (((g_GameState.f4 & 0x40) != 0) & 0xFF)); return; }
