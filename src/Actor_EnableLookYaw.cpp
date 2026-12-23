struct S { char pad[0x630]; char v[4]; };
extern "C" void LookAt_EnableYaw(void*);
extern "C" void Actor_EnableLookYaw(S* s){ LookAt_EnableYaw(s->v); }
