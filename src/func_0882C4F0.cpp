struct S { char pad[0x50]; char v[4]; };
extern "C" void Camera_ApplyViewport(void*);
extern "C" void func_0882C4F0(S* s){ Camera_ApplyViewport(s->v); }
