struct S { char pad[0x54C]; float v; };
extern "C" float GameCamera_GetFov(S* s){ return s->v; }
