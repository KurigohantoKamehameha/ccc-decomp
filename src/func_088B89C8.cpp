/* 0x088B89C8 — matches SNC 1.2.7503.0 -O2 -Xc=cp.
 * Small function with calls or branches, drafted by tools/translate2.py (fields named by offset). */
struct S1;
struct S2;
struct S3;
struct S1 { S2* f0; char pad4[0x20]; int f24; };
struct S2 { char pad0[0x4]; S3* f4; };
struct S3 { char pad0[0x88]; int f88; };
extern "C" int func_088B89C8(S1* p0, int p1){ if (p0->f0 == 0) { return 0; } if (p0->f0->f4 == 0) { return 0; } if (p0->f0->f4->f88 == 0) { return 0; } if (p1 < 0) { return 0; } if ((p1 < p0->f24) == 0) { return 0; } return (p0->f0->f4->f88 + ((p1 << 9) - (p1 << 5))); }
