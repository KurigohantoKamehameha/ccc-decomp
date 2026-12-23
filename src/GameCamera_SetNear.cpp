struct S { char pad[0x50]; char v[4]; };
extern "C" void Camera_SetNear(void*);
extern "C" void GameCamera_SetNear(S* s){ Camera_SetNear(s->v); }
