struct S { char pad[0x50]; char v[4]; };
extern "C" void Camera_GetInverseRotation(void*);
extern "C" void GameCamera_GetInverseRotation(S* s){ Camera_GetInverseRotation(s->v); }
