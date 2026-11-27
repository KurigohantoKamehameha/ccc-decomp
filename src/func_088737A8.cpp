/* 0x088737A8 — matches SNC 1.2.7503.0 -O2 CPP. */
struct V { unsigned char v; bool f; };
struct S { char pad[160]; char m[20]; unsigned char b; };
extern "C" void func_089A04A4(void *, struct V *);
extern "C" void func_088737A8(struct S *s){ struct V t; t.v = s->b; t.f = true; func_089A04A4(s->m, &t); }
