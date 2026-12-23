struct S1;
struct S1 { char pad0[0x15C]; int f15C; };
extern "C" S1* D_08A28D70;
extern "C" char D_089B8EA8[];
extern "C" int SaveMenu_IsState(void*, void*);
extern "C" int SaveMenu_SetPhase(void*, int);
extern "C" void SaveMenu_Start(void){ if (!(D_08A28D70 == 0)) { int r0 = SaveMenu_IsState(((char*)D_08A28D70 + 332), (&D_089B8EA8)); if (!(r0 == 0)) { if (!(D_08A28D70->f15C != 0)) { SaveMenu_SetPhase(((char*)D_08A28D70 + 332), 0x1); } } } return; }
