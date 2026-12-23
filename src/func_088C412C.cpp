struct S1;
struct S1 { char pad0[0x48]; int f48; };
extern "C" S1* g_HuntingHud;
extern "C" void func_088C412C(void){ if (g_HuntingHud == 0) { return; } g_HuntingHud->f48 = (g_HuntingHud->f48 | 0x4); return; }
