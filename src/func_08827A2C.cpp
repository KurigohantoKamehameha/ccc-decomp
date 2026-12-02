/* 0x08827A2C — matches SNC 1.2.7503.0 -O2 CPP. */
struct P { char pad[0x24]; short h22; char p24[4]; short h28; char p2a[8]; short h32; char p34[4]; short h38; };
struct S { char pad[0x1B8C]; P *p; int f1B90; };
extern "C" int func_08826A4C(S *); extern "C" int func_08826BC0(S *); extern "C" void func_08826D0C(S *, int);
extern "C" int func_08827A2C(S *s, int b){ int r = -1; if (s->p) { switch (func_08826A4C(s)) { case 1: { P *p = s->p; if (!b) r = p->h32; else r = p->h38; } break; case 2: { P *p = s->p; if (!b) r = p->h22; else r = p->h28; } break; } } return r; }

