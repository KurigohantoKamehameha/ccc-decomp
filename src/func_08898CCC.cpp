struct S { char pad[0x324]; void* v; };
extern "C" void func_088A438C(void*);
extern "C" void func_08898CCC(S* s){ func_088A438C(s->v); }
