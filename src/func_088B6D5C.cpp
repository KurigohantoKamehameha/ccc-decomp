/* 0x088B6D5C — matches SNC 1.2.7503.0 -O2 -Xc=cp.
 * Straight-line function, drafted by tools/translate.py (fields named by offset). */
struct S1;
struct S3;
struct S1 { S3* f0; };
struct S3 { int f0; };
extern "C" void func_088B6D5C(S1* p0){ p0->f0->f0 = (p0->f0->f0 ^ 0x20); p0->f0->f0 = (p0->f0->f0 & -3); }
