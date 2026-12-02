/* 0x0889A950 — matches SNC 1.2.7503.0 -O2 CPP. */
struct M { int x; };
struct S { char pad[0x50]; M m50; };
extern "C" int func_088B6C88(M *); extern "C" void func_0889A928(M *); extern "C" void func_088B8F00(M *);
struct R { M *p; R(M *q) : p(q) {} };
extern "C" void func_0889A950(S *s){ R r(&s->m50); if (func_088B6C88(r.p)) func_0889A928(r.p); else func_088B8F00(r.p); }

