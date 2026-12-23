struct S { char pad[0x50]; char v[4]; };
extern "C" void Camera_BuildView(void*);
extern "C" void GameCamera_BuildView(S* s){ Camera_BuildView(s->v); }
