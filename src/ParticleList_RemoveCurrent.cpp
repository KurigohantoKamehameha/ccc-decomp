extern "C" {
struct Q { char pad[0x240]; short next; short Get() { return next; } void Set(short v) { next = v; } };
struct S { short current; short previous; short nextIndex; short first; short next; unsigned short count; };
void ParticleList_RemoveCurrentStub(int);
Q *ParticlePool_Get(int);
void ParticlePool_Free(int);
void ParticleList_RemoveCurrent(S *s)
{
    if (s == 0) return;
    ParticleList_RemoveCurrentStub(s->previous);
    if (s->previous == s->next) s->next = s->current;
    if (s->current >= 0) {
        Q *a = ParticlePool_Get(s->current);
        Q *b = ParticlePool_Get(s->previous);
        a->Set(b->Get());
        s->nextIndex = b->next;
        ParticlePool_Free(s->previous);
        s->previous = s->current;
    } else {
        Q *b = ParticlePool_Get(s->previous);
        s->first = s->nextIndex = b->next;
        ParticlePool_Free(s->previous);
        s->previous = -1;
    }
    if (s->count > 0) s->count--;
}

}
