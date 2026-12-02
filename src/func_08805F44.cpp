struct S { char pad[0x14B7]; char v[4]; };
extern "C" void Flag_Get(void*);
extern "C" void func_08805F44(S* s){ Flag_Get(s->v); }
