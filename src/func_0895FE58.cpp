/* 0x0895FE58 — matches SNC 1.2.7503.0 -O2 CPP. */
struct E { unsigned flags; char pad[0x6C0 - 4]; };
struct S { int a, b; E *e; };
extern "C" void func_0895FE58(S *s, int i){ E *e = &s->e[i]; if (e && (e->flags & 1)) { e->flags &= ~1; e->flags |= 0x20; } }
