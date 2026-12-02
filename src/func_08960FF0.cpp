/* 0x08960FF0 — matches SNC 1.2.7503.0 -O2 CPP. */
struct E { int a; int id; char pad[0x28]; };
struct V { char pad[0x150]; E *b; E *e; };
extern "C" E *func_08960CF0(V *); extern "C" E *func_08960D20(V *);
extern "C" int func_08960FF0(V *v, E *k){ if (v->e - v->b) { E *end; for (E *it = func_08960CF0(v), *x = (end = func_08960D20(v), (E *)0); it != end; it++) { if (it && it->id == k->id) return 1; } } return 0; }
