/* 0x088E5C1C — matches SNC 1.2.7503.0 -O2 -Xc=cp.
 * Interpolates a keyframe: o = a + (b - a) / dur * t for five floats (times in 1/256 units). */
struct K { int f0; float f4, f8, fC, f10; int pad14[2]; float f1C; int pad20[2]; int f28; int f2C; };
extern "C" void func_088E5C1C(void* self, K* o, const K* a, const K* b, float dur, float t){ float D = dur * (1.0f / 256); float T = t * (1.0f / 256); o->f4 = a->f4 + (b->f4 - a->f4) / D * T; o->f8 = a->f8 + (b->f8 - a->f8) / D * T; o->fC = a->fC + (b->fC - a->fC) / D * T; o->f10 = a->f10 + (b->f10 - a->f10) / D * T; o->f1C = a->f1C + (b->f1C - a->f1C) / D * T; o->f28 = -1; o->f2C = 0; }
