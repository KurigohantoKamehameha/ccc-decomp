/* 0x088CA4DC — matches SNC 1.2.7503.0 -O2 CPP. */
struct V { int a; int b; bool f; };
struct S { char pad[0x110]; char m[0x14]; int a; int b; };
extern "C" void func_089A45DC(void *, struct V *);
extern "C" void func_088CA4DC(struct S *s){ struct V t; t.a = s->a; t.b = s->b; t.f = true; func_089A45DC(s->m, &t); }
