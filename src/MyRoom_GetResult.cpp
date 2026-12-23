struct S { char pad[0x1BC]; int v; };
extern "C" int MyRoom_GetResult(S* s){ return s->v; }
