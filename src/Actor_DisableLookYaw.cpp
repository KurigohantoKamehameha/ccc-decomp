struct S { char pad[0x630]; char v[4]; };
extern "C" void LookAt_DisableYaw(void*);
extern "C" void Actor_DisableLookYaw(S* s){ LookAt_DisableYaw(s->v); }
