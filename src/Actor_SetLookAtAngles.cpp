struct S { char pad[0x630]; char v[4]; };
extern "C" void LookAt_SetAngles(void*);
extern "C" void Actor_SetLookAtAngles(S* s){ LookAt_SetAngles(s->v); }
