struct S { char pad[0x630]; char v[4]; };
extern "C" void LookAt_EnablePitch(void*);
extern "C" void Actor_EnableLookPitch(S* s){ LookAt_EnablePitch(s->v); }
