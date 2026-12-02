struct S { char pad[0x50]; char v[4]; };
extern "C" void func_088F2B68(void*);
extern "C" void func_0882E244(S* s){ func_088F2B68(s->v); }
