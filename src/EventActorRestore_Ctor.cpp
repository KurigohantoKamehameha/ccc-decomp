struct S1;

struct S1 {
    int actorId;
    int level;
    int who;
};

extern "C" S1 *EventActorRestore_Ctor(S1 *p0)
{
    p0->actorId = -1;
    p0->level = 0;
    p0->who = -1;
    return p0;
}
