struct S { char pad[0x50]; char v[4]; };
extern "C" void Camera_GetYaw(void*);
extern "C" void func_0882E0DC(S* s){ Camera_GetYaw(s->v); }
