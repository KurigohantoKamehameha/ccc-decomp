struct S1;
struct S1 { char pad0[0x84]; int f84; };
extern "C" S1 g_Save;
extern "C" void func_08806C08(int p0){ g_Save.f84 = p0; }
