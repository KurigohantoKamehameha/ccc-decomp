struct S { char pad[0x4DC]; unsigned char v; };
extern "C" unsigned char GameCamera_IsMoveDone(S* s){ return s->v; }
