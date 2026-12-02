/* 0x088CE290 — matches SNC 1.2.7503.0 -O2 CPP. */
struct R { int a; int b; int c; int d; int e; int f; unsigned char g; };
struct S2 { char pad[0x50]; char m50[0x110 - 0x50]; char m110[0x14]; int a; int x128; int c, d, e, f; unsigned char g; char p2[0x1B4 - 0x13D]; int on; char p3[(0x5BC - 0x1B8) + 12]; int b; };
extern "C" void func_089A4908(void *, struct R *);
extern "C" void func_088B6B50(void *, int, int, int);
extern "C" void func_089A4900(void *, int);
extern "C" void func_088CE290(struct S2 *s){ struct R r; r.a = s->a; r.c = s->c; r.d = s->d; r.e = s->e; r.f = s->f; r.g = s->g; r.b = s->b; func_089A4908(s->m110, &r); s->on = 4; func_088B6B50(s->m50, 13, 1, 0); func_089A4900(s->m110, 17); }

