/* 0x08894F54 — matches SNC 1.2.7503.0 -O2 CPP. */
struct V { unsigned char v; bool f; };
struct S { char pad[2140]; char m[20]; unsigned char b; };
extern "C" void func_089A2694(void *, struct V *);
extern "C" void func_08894F54(struct S *s){ struct V t; t.v = s->b; t.f = true; func_089A2694(s->m, &t); }
