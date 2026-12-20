struct M { int x; };
struct S { char pad[0x50]; M m50; };
extern "C" int Layout_IsMotionEnd(M *); extern "C" void func_0889A68C(M *); extern "C" void func_088B8F00(M *);
struct R { M *p; R(M *q) : p(q) {} };
extern "C" void func_0889A6B4(S *s){ R r(&s->m50); if (Layout_IsMotionEnd(r.p)) func_0889A68C(r.p); else func_088B8F00(r.p); }
