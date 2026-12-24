struct S1;

struct S1 {
    int actorId;
    int level;
    int who;
};

extern "C" void *EventActorRestore_Ctor(void *p0Arg)
{
    S1 *p0 = (S1 *)p0Arg;
    p0->actorId = -1;
    p0->level = 0;
    p0->who = -1;
    return p0;
}
