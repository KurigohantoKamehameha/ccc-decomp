/* 0x088A5120 — matches SNC 1.2.7503.0 -O2 CPP. */
struct V { int v; bool f; };
struct S { char pad[0xB0]; char m[0x14]; int b; };
extern "C" void func_089A38F0(void *, struct V *);
extern "C" void func_088A5120(struct S *s){ struct V t; t.v = s->b; t.f = true; func_089A38F0(s->m, &t); }
