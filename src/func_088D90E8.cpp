struct S { char pad[0x1C0]; void* v; };
extern "C" void func_088D759C(void*);
extern "C" void func_088D90E8(S* s){ func_088D759C(s->v); }
