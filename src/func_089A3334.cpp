/* 0x089A3334 — matches SNC 1.2.7503.0 -O2 -Xc=cp. */
struct S1;
struct S3;
struct S2;
struct S1 { S3* f0; int f4; };
struct S3 { int f0[1]; };
struct S2 { int f0; };
extern "C" int func_089A3334(S1* p0, S2* p1, int p2){ if (p0->f0 == 0) { return 0; } if (((unsigned int)p2 < (unsigned int)p0->f4) == 0) { return 0; } p0->f0->f0[p2] = p1->f0; return 0x1; }
