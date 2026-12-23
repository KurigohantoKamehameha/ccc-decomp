struct S { char pad[0x630]; char v[4]; };
extern "C" void LookAt_DisablePitch(void*);
extern "C" void Actor_DisableLookPitch(S* s){ LookAt_DisablePitch(s->v); }
