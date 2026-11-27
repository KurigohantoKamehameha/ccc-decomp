/* 0x0887334C — matches SNC 1.2.7503.0 -O2 -Xc=cp. */
struct V { unsigned char v; unsigned char f; };
struct S { char pad[160]; char m[21]; unsigned char b; };
extern "C" void func_089A04A4(void *, struct V *);
extern "C" void func_0887334C(struct S *s){ struct V t; t.v = 0; t.f = s->b; func_089A04A4(s->m, &t); }
