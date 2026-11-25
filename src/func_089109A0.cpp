/* 0x089109A0 — matches SNC 1.2.7503.0 -O2 -Xc=cp.
 * Feeds the next block of a streamed ATRAC file to the decoder (sceAtracAddStreamData). */
struct O { int a[5]; int f14; int p18[3]; unsigned char b24; char p[15]; int f34; };
extern "C" int func_0890D84C(int);
extern "C" int sceAtracAddStreamData(int, unsigned int);
extern "C" void func_089109A0(O* o){ int n = func_0890D84C(o->f34); if (n < 0) return; if (sceAtracAddStreamData(o->f14, n) < 0) return; o->b24 = 0; }
