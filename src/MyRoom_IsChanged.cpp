struct S { char pad[0x5E4]; unsigned char v; };
extern "C" unsigned char MyRoom_IsChanged(S* s){ return s->v; }
