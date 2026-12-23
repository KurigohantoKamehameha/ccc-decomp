struct S { char pad[0x48]; int v; };
extern "C" void DemoScene_StartWait(S* s){ s->v = 10; }
