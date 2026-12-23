struct S1;
struct S1 { char pad0[0x4]; signed char f4; };
extern "C" int KeyAnim_IsConstant(S1* p0){  return ((unsigned int)(p0->f4 & 0x10) >> 4); }
