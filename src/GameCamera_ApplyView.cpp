struct S { char pad[0x50]; char v[4]; };
extern "C" void Camera_ApplyView(void*);
extern "C" void GameCamera_ApplyView(S* s){ Camera_ApplyView(s->v); }
