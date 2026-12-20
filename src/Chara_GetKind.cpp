struct S { char pad[0x1B90]; void* v; };
extern "C" void CharaId_Kind(void*);
extern "C" void Chara_GetKind(S* s){ CharaId_Kind(s->v); }
