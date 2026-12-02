struct S { char pad[0x14B7]; char v[4]; };
extern "C" void Flag_Set(void*);
extern "C" void func_08805F28(S* s){ Flag_Set(s->v); }
