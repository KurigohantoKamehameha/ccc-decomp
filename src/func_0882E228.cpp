struct S { char pad[0x50]; char v[4]; };
extern "C" void func_088F2B4C(void*);
extern "C" void func_0882E228(S* s){ func_088F2B4C(s->v); }
