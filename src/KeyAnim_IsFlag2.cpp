struct S1;
struct S1 { char pad0[0x4]; signed char f4; };
extern "C" int KeyAnim_IsFlag2(S1* p0){  return ((unsigned int)(p0->f4 & 0x2) >> 1); }
