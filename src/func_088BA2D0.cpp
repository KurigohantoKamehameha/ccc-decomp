struct S1;
struct S1 { char pad0[0x4]; int f4; };
extern "C" int func_088BA304(int, int, int);
extern "C" void func_088BA2D0(S1* p0, int p1){ if (p0 == 0) { return; } func_088BA304(p0->f4, p1, p0->f4); return; }
