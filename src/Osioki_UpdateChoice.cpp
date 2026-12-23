struct S1;
struct S1 { char pad0[0x320]; int f320; };
extern "C" int Osioki_UpdateOneChoice(S1*, int);
extern "C" int Osioki_UpdateTwoChoices(S1*, int);
extern "C" int Osioki_UpdateChoice(S1* p0){ if (!(p0->f320 != 0)) { int r1 = Osioki_UpdateTwoChoices(p0, p0->f320); return r1; } int r0 = Osioki_UpdateOneChoice(p0, p0->f320); return r0; }
