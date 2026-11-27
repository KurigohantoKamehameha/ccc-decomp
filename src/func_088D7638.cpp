/* 0x088D7638 — matches SNC 1.2.7503.0 -O2 -Xc=cp. */
struct R { char pad[0x84]; struct { int k; char p[0x84]; } a[15], b[15]; };
extern "C" int func_088D7638(struct R *s, int v){ for (int i = 0; i < 15; i++) { if (s->a[i].k == v) return 1; if (s->b[i].k == v) return 1; } return 0; }
