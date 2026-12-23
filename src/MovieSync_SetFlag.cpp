struct S { char pad[0x4]; void* v; };
extern "C" void MovieFlags_Set(void*);
extern "C" void MovieSync_SetFlag(S* s){ MovieFlags_Set(s->v); }
