/* 0x088E13F8 — matches SNC 1.2.7503.0 -O2 -Xc=cp.
 * Copies an 8-word record if the source exists. */
struct R8 { int w[8]; };
extern "C" int func_088E13F8(const R8* s, R8* d){ if (s) { *d = *s; return 1; } return 0; }
