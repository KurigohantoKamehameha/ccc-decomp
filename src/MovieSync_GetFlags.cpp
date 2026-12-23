struct S { char pad[0x4]; void* v; };
extern "C" void MovieFlags_Get(void*);
extern "C" void MovieSync_GetFlags(S* s){ MovieFlags_Get(s->v); }
