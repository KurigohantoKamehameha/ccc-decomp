/* 0x089028BC — matches SNC 1.2.7503.0 -O2 -Xc=cp. */
struct S1;
struct S1 { int f0; char pad4[0x1F0]; int f1F4; char pad1F8[0x4]; int f1FC; char pad200[0x4]; int f204; int f208; char pad20C[0x4]; int f210; int f214; };
extern "C" int func_088E1B68(int);
extern "C" int func_08902A34(S1*);
extern "C" int func_0890298C(S1*);
extern "C" void func_089028BC(S1* p0){ if (!(p0->f214 == 0)) { func_088E1B68(p0->f214); p0->f214 = 0; } if (!(p0->f210 == 0)) { func_08902A34(p0); func_088E1B68(p0->f210); p0->f210 = 0; } if (!(p0->f1F4 == 0)) { func_088E1B68(p0->f1F4); p0->f1F4 = 0; } if (!(p0->f1FC == 0)) { func_088E1B68(p0->f1FC); p0->f1FC = 0; } if (!(p0->f208 == 0)) { func_088E1B68(p0->f208); p0->f208 = 0; } if (!(p0->f204 == 0)) { func_0890298C(p0); func_088E1B68(p0->f204); p0->f204 = 0; } p0->f0 = (p0->f0 & -33); return; }
