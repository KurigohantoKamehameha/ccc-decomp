extern "C" int D_08A28D70;
extern "C" char D_089B8EA8[];
extern "C" int SaveMenu_IsState(int, void*);
extern "C" int SaveMenu_IsReady(void){ if (D_08A28D70 == 0) { return 0; } int r0 = SaveMenu_IsState((D_08A28D70 + 332), (&D_089B8EA8)); return r0; }
