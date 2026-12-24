struct S { char pad[0x630]; char v[4]; };
extern "C" void LookAt_ClearHold(void*);
extern "C" void Actor_ClearLookAtHold(S* s){ LookAt_ClearHold(s->v); }
