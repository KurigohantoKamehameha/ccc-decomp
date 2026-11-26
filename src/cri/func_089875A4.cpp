/* 0x089875A4 — matches Sony psp-gcc 1.7.1 (GCC 3.3.3) -O2 -G0. */
struct S1;
struct S2;
struct S1 { unsigned char f0; unsigned char f1; unsigned char f2; unsigned char f3; unsigned char f4; unsigned char f5; unsigned char f6; unsigned char f7; unsigned char f8; unsigned char f9; unsigned char fA; unsigned char fB; unsigned char fC; unsigned char fD; unsigned char fE; unsigned char fF; unsigned char f10; unsigned char f11; unsigned char f12; unsigned char f13; unsigned char f14; unsigned char f15; unsigned char f16; unsigned char f17; };
struct S2 { unsigned char f0; unsigned char f1; short f2; int f4; int f8; int fC; short f10; short f12; int f14; };
extern "C" int func_089875A4(S1* p0, S2* p1){ p1->f0 = p0->f0; p1->f1 = p0->f1; p1->f2 = (p0->f3 | (p0->f2 << 8)); p1->f4 = ((((p0->f4 << 24) | (p0->f5 << 16)) | (p0->f6 << 8)) | p0->f7); p1->f8 = ((((p0->f8 << 24) | (p0->f9 << 16)) | (p0->fA << 8)) | p0->fB); p1->fC = ((((p0->fC << 24) | (p0->fD << 16)) | (p0->fE << 8)) | p0->fF); p1->f10 = (p0->f11 | (p0->f10 << 8)); p1->f12 = (p0->f13 | (p0->f12 << 8)); p1->f14 = ((((p0->f14 << 24) | (p0->f15 << 16)) | (p0->f16 << 8)) | p0->f17); return 24; }
