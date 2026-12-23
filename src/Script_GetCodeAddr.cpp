struct S1;
struct S1 { char pad0[0x44]; int f44; };
extern "C" int Script_GetCodeAddr(S1* p0, int p1){  return (p0->f44 + p1); }
