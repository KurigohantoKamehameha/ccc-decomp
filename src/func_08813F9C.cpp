struct S1;
struct S1 { char pad0[0x70]; int f70; };
extern "C" int func_08815494();
extern "C" int func_08813F9C(S1* p0){ int r0 = func_08815494(); p0->f70 = 0x2; return r0; }
