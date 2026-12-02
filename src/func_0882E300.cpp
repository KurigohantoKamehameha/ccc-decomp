struct S { char pad[0x50]; char v[4]; };
extern "C" void func_088F35D8(void*);
extern "C" void func_0882E300(S* s){ func_088F35D8(s->v); }
