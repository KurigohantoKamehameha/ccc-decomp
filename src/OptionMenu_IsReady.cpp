extern "C" int D_08A28C88;
extern "C" char D_089B8630[];
extern "C" int OptionMenu_IsState(int, void*);
extern "C" int OptionMenu_IsReady(void){ if (D_08A28C88 == 0) { return 0; } int r0 = OptionMenu_IsState((D_08A28C88 + 2140), (&D_089B8630)); return r0; }
