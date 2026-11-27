/* 0x08878B80 — matches SNC 1.2.7503.0 -O2 CPP. */
struct V { bool f; unsigned char v; };
struct S { char pad[176]; char m[21]; unsigned char b; };
extern "C" void func_089A0A44(void *, struct V *);
extern "C" void func_08878B80(struct S *s){ struct V t; t.v = s->b; t.f = true; func_089A0A44(s->m, &t); }
