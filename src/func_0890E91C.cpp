/* 0x0890E91C — matches SNC 1.2.7503.0 -O2 -Xc=cp.
 * Key repeat test: true on the first frame, then every mod frames after th frames held. */
struct Btn { int fC; unsigned int f10; };
struct Pad { unsigned char b0; char p[3]; int f4; int f8; Btn e[16]; };
extern "C" unsigned char func_0890E91C(Pad* p, int i, int mod, unsigned int th){ int r; int d; if (p->e[i].f10 == 1) return 1; if (p->e[i].f10 < th) return 0; d = p->e[i].f10 - th; r = 0; if (d == 0 || d % mod == 0) r = 1; return r; }
