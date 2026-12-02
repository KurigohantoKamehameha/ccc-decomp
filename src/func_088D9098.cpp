struct S { char pad[0x1C0]; void* v; };
extern "C" void func_088D68A8(void*);
extern "C" void func_088D9098(S* s){ func_088D68A8(s->v); }
