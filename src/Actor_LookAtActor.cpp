extern "C" int LookAt_SetActorTarget(int, int);
extern "C" int Actor_LookAtActor(int p0, int p1, int p2){ int r0 = LookAt_SetActorTarget((p0 + 1584), p2); return r0; }
