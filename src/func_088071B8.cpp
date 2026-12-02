struct S1;
struct S1 { char pad0[0x54]; int f54; };
extern "C" S1 D_08AF5E18;
extern "C" int func_088071B8(void){  return D_08AF5E18.f54; }
