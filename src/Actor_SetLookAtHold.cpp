struct S { char pad[0x630]; char v[4]; };
extern "C" void LookAt_SetHold(void*);
extern "C" void Actor_SetLookAtHold(S* s){ LookAt_SetHold(s->v); }
