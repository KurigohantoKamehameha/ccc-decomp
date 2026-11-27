/* 0x088AFB78 — matches SNC 1.2.7503.0 -O2 CPP. */
struct V { unsigned char v; bool f; };
struct S { char pad[272]; char m[20]; unsigned char b; };
extern "C" void func_089A3EFC(void *, struct V *);
extern "C" void func_088AFB78(struct S *s){ struct V t; t.v = s->b; t.f = true; func_089A3EFC(s->m, &t); }
