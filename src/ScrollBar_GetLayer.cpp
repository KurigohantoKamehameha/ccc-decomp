struct S { char pad[0x34]; int v; };
extern "C" int ScrollBar_GetLayer(S* s){ return s->v; }
