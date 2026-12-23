struct S1;
struct S1 { char pad0[0xC]; signed char fC; };
extern "C" int Trail_IsDone(S1* p0){  return ((unsigned int)(p0->fC & 0x2) >> 1); }
