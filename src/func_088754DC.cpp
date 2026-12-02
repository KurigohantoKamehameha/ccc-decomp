/* 0x088754DC — matches SNC 1.2.7503.0 -O2 CPP. */
struct Q { char pad[0x18]; unsigned char b18; };
struct T { char pad[0x8EC]; int m; char p8f0[0x900 - 0x8F0]; Q q; };
extern "C" T *D_08B64F80; extern "C" int func_089A086C(int *, const char *); extern "C" char D_089B4F30[1];
extern "C" unsigned char func_088754DC(void){ T *t = D_08B64F80; if (!t) return 0; Q *q = &t->q; int r = 0; if (func_089A086C(&t->m, D_089B4F30) != 0 && q->b18 == 0) r = 1; return r; }
