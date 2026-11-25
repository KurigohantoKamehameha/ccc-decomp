/* 0x089407B4 — matches SNC 1.2.7503.0 -O2 -Xc=cp.
 * Function with calls or branches, drafted by tools/translate2.py (fields named by offset). */
struct S2;
struct S1;
struct S2 { float f0; float f4; float f8; float fC; float f10; float f14; float f18; float f1C; float f20; float f24; float f28; float f2C; float f30; float f34; float f38; float f3C; };
struct S1 { float f0; float f4; float f8; float fC; float f10; float f14; float f18; float f1C; float f20; float f24; float f28; float f2C; float f30; float f34; float f38; float f3C; };
extern "C" int D_08A27468;
extern "C" S1* func_088F2CE4(int);
extern "C" void* func_089407B4(S2* p0){ if (p0 == 0) { return 0; } if (D_08A27468 == 0) { return 0; } S1* r0 = func_088F2CE4((D_08A27468 + 80)); p0->f0 = r0->f0; p0->f4 = r0->f4; p0->f8 = r0->f8; p0->fC = r0->fC; p0->f10 = r0->f10; p0->f14 = r0->f14; p0->f18 = r0->f18; p0->f1C = r0->f1C; p0->f20 = r0->f20; p0->f24 = r0->f24; p0->f28 = r0->f28; p0->f2C = r0->f2C; p0->f30 = r0->f30; p0->f34 = r0->f34; p0->f38 = r0->f38; p0->f3C = r0->f3C; return p0; }
