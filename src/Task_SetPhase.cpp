struct S { char pad[0x10]; int v; };
extern "C" void Task_SetPhase(S* s, int x){ s->v = x; }
