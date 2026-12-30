struct S1;
struct S1 { char pad0[0x64]; int f64; char pad68[0x24]; int f8C; };
extern "C" int func_0897724C(int);
extern "C" int func_0897718C(S1*);
extern "C" void func_08977140(S1* p0){ if (p0->f64 == 1) { func_0897724C(p0->f8C); return; } if (p0->f64 == 0) { func_0897718C(p0); return; } return; }
