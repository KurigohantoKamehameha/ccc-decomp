struct S { char pad[0x50]; char v[4]; };
extern "C" void func_088F2BC0(void*);
extern "C" void func_0882C528(S* s){ func_088F2BC0(s->v); }
