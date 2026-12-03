struct S1;
struct S1 { char pad0[0x54]; int f54; };
extern "C" S1 g_Save;
extern "C" void func_08807198(int p0){ if (p0 < 0) { return; } if ((p0 < 3) == 0) { return; } g_Save.f54 = p0; return; }
