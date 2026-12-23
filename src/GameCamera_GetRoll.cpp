struct S { char pad[0x540]; float v; };
extern "C" float GameCamera_GetRoll(S* s){ return s->v; }
