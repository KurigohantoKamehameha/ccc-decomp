struct S { char pad[0x14B7]; char v[4]; };
extern "C" void func_08805734(void*);
extern "C" void func_08805F28(S* s){ func_08805734(s->v); }
