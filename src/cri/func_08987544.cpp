/* 0x08987544 — matches Sony psp-gcc 1.7.1 (GCC 3.3.3) -O2 -G0. */
struct S1;
struct S2;
struct S1 { unsigned char f0; unsigned char f1; unsigned char f2; unsigned char f3; unsigned char f4; unsigned char f5; unsigned char f6; unsigned char f7; };
struct S2 { int f0; int f4; };
extern "C" int func_08987544(S1* p0, S2* p1){ p1->f0 = ((((p0->f0 << 24) | (p0->f1 << 16)) | (p0->f2 << 8)) | p0->f3); p1->f4 = ((((p0->f4 << 24) | (p0->f5 << 16)) | (p0->f6 << 8)) | p0->f7); return 8; }
