extern "C" int D_08A29338;
extern "C" int Layout_SetFlags(int, int, int);
extern "C" int Layout_ClearFlags(int, int, int);
extern "C" int Osioki_ToggleLayoutFlags(int p0, int p1){ if (!((p1 & 0xFF) == 0)) { int r1 = Layout_ClearFlags((p0 + 368), D_08A29338, D_08A29338); return r1; } int r0 = Layout_SetFlags((p0 + 368), D_08A29338, D_08A29338); return r0; }
