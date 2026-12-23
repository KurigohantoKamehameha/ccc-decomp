struct S1;
struct S1 { char pad0[0x10]; int f10; int f14; };
extern "C" int LookTurn_IsDone(S1* p0){  return ((p0->f14 < p0->f10) ^ 0x1); }
