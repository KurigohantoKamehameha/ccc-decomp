struct S1;
struct S1 { int f0; };
extern "C" int Mob_Delete(int);
extern "C" int func_088B9AD8(S1* p0){ if (p0->f0 == 0) { return 0; } Mob_Delete(p0->f0); p0->f0 = 0; return 0x1; }
