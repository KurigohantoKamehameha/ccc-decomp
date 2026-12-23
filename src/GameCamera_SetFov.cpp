struct S1;
struct S1 { char pad0[0x54C]; float f54C; };
extern "C" int Camera_SetFov(void*);
extern "C" int GameCamera_SetFov(S1* p0, float x0){ p0->f54C = x0; int r0 = Camera_SetFov(((char*)p0 + 80)); return r0; }
