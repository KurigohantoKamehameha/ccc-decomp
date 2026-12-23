struct S { char pad[0x324]; void* v; };
extern "C" void SgEntry_GetCharaCode(void*);
extern "C" void Osioki_GetCharaCode(S* s){ SgEntry_GetCharaCode(s->v); }
