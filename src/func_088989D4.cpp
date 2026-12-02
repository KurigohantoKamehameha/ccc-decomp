struct S1;
struct S1 { char pad0[0x92C]; int f92C; };
extern "C" int func_08954C44(int);
extern "C" void func_088989D4(S1* p0){ if (p0->f92C == 0) { return; } func_08954C44(p0->f92C); p0->f92C = 0; return; }
