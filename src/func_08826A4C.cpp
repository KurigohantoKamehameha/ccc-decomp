struct S { char pad[0x1B90]; void* v; };
extern "C" void CharaId_Kind(void*);
extern "C" void func_08826A4C(S* s){ CharaId_Kind(s->v); }
