/* 0x088F6040 — matches SNC 1.2.7503.0 -O2 -Xc=cp.
 * Sets or clears flag 2 at +4. */
struct F { int f0; unsigned int f4; };
extern "C" void func_088F6040(F* o, unsigned char on){ if (o) { if (on) o->f4 |= 2; else o->f4 &= ~2; } }
