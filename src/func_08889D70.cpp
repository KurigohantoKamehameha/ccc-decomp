struct S1;
struct S1 { char pad0[0x4D0]; unsigned char f4D0; };
extern "C" S1 D_08B65000;
extern "C" unsigned char func_08889D70(void){  return D_08B65000.f4D0; }
