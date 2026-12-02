struct S { char pad[0x8]; int v; };
extern "C" int ScriptOp_12(S* s){ return s->v; }
