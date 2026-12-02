struct S1;
struct S1 { char pad0[0xB4]; int fB4; };
extern "C" int func_088CBC14(S1*, int);
extern "C" int func_088CBD48(S1* p0){ int r0 = func_088CBC14(p0, p0->fB4); return r0; }
