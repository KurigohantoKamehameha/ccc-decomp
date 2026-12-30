struct S { char pad[0x34]; void* v; };
extern "C" void criThread_SetPriority(void*, int);
extern "C" void func_089855A4(S* s, int priority){ criThread_SetPriority(s->v, priority); }
