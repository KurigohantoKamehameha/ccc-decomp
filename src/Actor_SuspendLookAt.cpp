struct S { char pad[0x630]; char v[4]; };
extern "C" void LookAt_Suspend(void*);
extern "C" void Actor_SuspendLookAt(S* s){ LookAt_Suspend(s->v); }
