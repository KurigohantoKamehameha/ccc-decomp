#include "game/layout.h"

struct M { int x; };
struct S { char pad[0x50]; M m50; };
extern "C" int Layout_IsMotionStop(void *); extern "C" void func_0889A928(M *); extern "C" void Layout_Update(void *);
struct R { M *p; R(M *q) : p(q) {} };
extern "C" void func_0889A950(S *s){ R r(&s->m50); if (Layout_IsMotionStop(r.p)) func_0889A928(r.p); else Layout_Update(r.p); }
