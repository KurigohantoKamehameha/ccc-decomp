struct S1;
struct S1 { char pad0[0xC]; int fC; };
extern "C" int func_0895BAC8();
extern "C" S1* AreaShape_FindByShape(int);
extern "C" int func_0895BCAC(void){ int r0 = func_0895BAC8(); if (r0 == 0) { return 0; } S1* r1 = AreaShape_FindByShape(r0); if (r1 == 0) { return 0; } return r1->fC; }
