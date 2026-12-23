struct S { char pad[0x14]; int v; };
extern "C" int MovieAudio_GetCount(S* s){ return s->v; }
