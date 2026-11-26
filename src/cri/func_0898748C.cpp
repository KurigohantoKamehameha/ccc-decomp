/* 0x0898748C — matches Sony psp-gcc 1.7.1 (GCC 3.3.3) -O2 -G0. */
struct S2;
struct S1;
struct S2 { char pad0[0x8]; unsigned char f8; unsigned char f9; unsigned char fA; unsigned char fB; };
struct S1 { int f0; };
extern "C" void func_0898748C(S2* p0, int p1, S1* p2){ if (((unsigned int)p1 < 4) != 0) { p2->f0 = -1; return; } p2->f0 = (((p0->f8 | (p0->f9 << 8)) | (p0->fA << 16)) | (p0->fB << 24)); return; }
