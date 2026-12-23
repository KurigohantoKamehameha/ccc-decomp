struct S { void* v; };
extern "C" void Mob_GetFlags(void*);
extern "C" void func_088B6D18(S* s){ Mob_GetFlags(s->v); }
