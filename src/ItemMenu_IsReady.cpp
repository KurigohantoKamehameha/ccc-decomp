extern "C" int D_08A28B28;
extern "C" char D_089B73A0[];
extern "C" int ItemMenu_IsState(int, void*);
extern "C" int ItemMenu_IsReady(void){ if (D_08A28B28 == 0) { return 0; } int r0 = ItemMenu_IsState((D_08A28B28 + 2700), (&D_089B73A0)); return r0; }
