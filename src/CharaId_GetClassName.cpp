struct S1;
struct S1 { int f0[1]; };
extern "C" S1 D_08A2838C;
extern "C" int CharaId_GetClass();
extern "C" int CharaId_GetClassName(void){ int r0 = CharaId_GetClass(); if (r0 == -1) { return 0; } return D_08A2838C.f0[r0]; }
