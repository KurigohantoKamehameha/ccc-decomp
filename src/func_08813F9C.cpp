struct S1;
struct S1 { char pad0[0x70]; int f70; };
extern "C" int CharaPack_Request();
extern "C" int func_08813F9C(S1* p0){ int r0 = CharaPack_Request(); p0->f70 = 0x2; return r0; }
