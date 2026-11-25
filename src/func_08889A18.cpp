/* 0x08889A18 — matches SNC 1.2.7503.0 -O2 -Xc=cp.
 * Straight-line function, drafted by tools/translate.py (fields named by offset). */
struct S1;
struct S1 { char pad0[0x70]; int f70; char pad74[0x38]; int fAC; int fB0; int fB4; int fB8; };
extern "C" void func_08889A18(S1* p0, int p1, int p2, int p3){ p0->fB4 = p1; p0->fB8 = p2; p0->fAC = 0; p0->fB0 = p3; p0->f70 = (((((((p1 << 24) >> 24) & 0xFF) << 24) | (((p0->f70 >> 16) & 0xFF) << 16)) | (((p0->f70 >> 8) & 0xFF) << 8)) | (p0->f70 & 0xFF)); }
