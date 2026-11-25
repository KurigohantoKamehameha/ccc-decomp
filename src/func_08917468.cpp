/* 0x08917468 — matches SNC 1.2.7503.0 -O2 -Xc=cp.
 * Small function with calls or branches, drafted by tools/translate2.py (fields named by offset). */
struct S1;
struct S2;
struct S3;
struct S1 { int f0; char pad4[0x2C]; int f30; int f34; };
struct S2 { int f0; };
struct S3 { int f0; };
extern "C" int sceKernelWaitSema(int, int, int);
extern "C" int sceKernelSignalSema(int, int);
extern "C" int func_08917468(S1* p0, S2* p1, S3* p2){ sceKernelWaitSema(p0->f0, 0x1, 0); p1->f0 = p0->f30; p2->f0 = p0->f34; sceKernelSignalSema(p0->f0, 0x1); return 0; }
