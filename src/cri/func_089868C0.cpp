/* 0x089868C0 — matches Sony psp-gcc 1.7.1 (GCC 3.3.3) -O2 -G0. */
struct S1;
struct S2;
struct S1 { unsigned char f0; unsigned char f1; unsigned char f2; unsigned char f3; };
struct S2 { char pad0[0x1C]; int f1C; };
extern "C" int func_089868C0(S2* p0, S1* p1){ if (((((p1->f0 << 24) | (p1->f1 << 16)) | (p1->f2 << 8)) | p1->f3) == 0) { return (0 + 0); } return (p0->f1C + ((((p1->f0 << 24) | (p1->f1 << 16)) | (p1->f2 << 8)) | p1->f3)); }
