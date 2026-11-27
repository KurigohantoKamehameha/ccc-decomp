/* 0x089A4DDC — matches SNC 1.2.7503.0 -O2 -Xc=cp. */
struct S1;
struct S1 { char pad0[0x80]; unsigned char f80; char pad81[0x3]; int f84; };
extern "C" S1* func_089A4DDC(S1* p0){ p0->f80 = 0; p0->f84 = -1; return p0; }
