struct S1;
struct S1 { char pad0[0x320]; int f320; };
extern "C" int Osioki_UpdateOpen(S1*, int);
extern "C" int func_0889A0BC(S1*, int);
extern "C" int func_088982C0(S1* p0){ if (!(p0->f320 != 0)) { int r1 = func_0889A0BC(p0, p0->f320); return r1; } int r0 = Osioki_UpdateOpen(p0, p0->f320); return r0; }
