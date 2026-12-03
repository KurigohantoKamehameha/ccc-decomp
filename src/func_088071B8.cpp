struct S1;
struct S1 { char pad0[0x54]; int f54; };
extern "C" S1 g_Save;
extern "C" int func_088071B8(void){  return g_Save.f54; }
