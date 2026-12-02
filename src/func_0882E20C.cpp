struct S { char pad[0x50]; char v[4]; };
extern "C" void func_088F2B54(void*);
extern "C" void func_0882E20C(S* s){ func_088F2B54(s->v); }
