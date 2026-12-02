struct S { char pad[0x1B90]; void* v; };
extern "C" void func_08823DAC(void*);
extern "C" void func_08826A4C(S* s){ func_08823DAC(s->v); }
