struct S1;
struct S1 { int f0; };
extern "C" int Mob_SetTime(int, int);
extern "C" void func_088B6D34(S1* p0){ if (p0->f0 == 0) { return; } Mob_SetTime(p0->f0, -1); return; }
