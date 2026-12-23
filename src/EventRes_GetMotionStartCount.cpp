struct S { char pad[0x2CF4]; int v; };
extern "C" int EventRes_GetMotionStartCount(S* s){ return s->v; }
