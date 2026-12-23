extern "C" int D_08A290D0;
extern "C" char D_089BACD0[];
extern "C" int StatusMenu_IsState(int, void*);
extern "C" int StatusMenu_IsReady(void){ if (D_08A290D0 == 0) { return 0; } int r0 = StatusMenu_IsState((D_08A290D0 + 3980), (&D_089BACD0)); return r0; }
