/* 0x08915750 — matches SNC 1.2.7503.0 -O2 -Xc=cp. */
struct S1;
struct S1 { char pad0[0x60C]; int f60C; char pad610[0x4]; int f614; char pad618[0x4]; int f61C; char pad620[0x4]; int f624; char pad628[0x4]; int f62C; };
extern "C" int func_0890C958(int);
extern "C" void func_08915750(S1* p0){ if (!(p0->f62C == 0)) { func_0890C958(p0->f62C); p0->f62C = 0; } if (!(p0->f60C == 0)) { func_0890C958(p0->f60C); p0->f60C = 0; } if (!(p0->f614 == 0)) { func_0890C958(p0->f614); p0->f614 = 0; } if (!(p0->f61C == 0)) { func_0890C958(p0->f61C); p0->f61C = 0; } if (!(p0->f624 == 0)) { func_0890C958(p0->f624); p0->f624 = 0; } return; }
