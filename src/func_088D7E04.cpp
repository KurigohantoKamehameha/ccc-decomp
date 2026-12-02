struct S1;
struct S1 { int f0; char pad4[0x1BC]; int f1C0; };
extern "C" int func_088D61DC(int);
extern "C" int func_088D7E04(S1* p0){ int r0 = func_088D61DC(p0->f1C0); p0->f0 = 0x1; return r0; }
