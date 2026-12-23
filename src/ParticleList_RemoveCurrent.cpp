extern "C" {
struct Q { char pad[0x240]; short f240; short Get() { return f240; } void Set(short v) { f240 = v; } };
struct S { short cur; short prev; short f4; short f6; short next; unsigned short wait; };
void func_0894D818(int);
Q *ParticlePool_Get(int);
void ParticlePool_Free(int);
void ParticleList_RemoveCurrent(S *s)
{
    if (s == 0) return;
    func_0894D818(s->prev);
    if (s->prev == s->next) s->next = s->cur;
    if (s->cur >= 0) {
        Q *a = ParticlePool_Get(s->cur);
        Q *b = ParticlePool_Get(s->prev);
        a->Set(b->Get());
        s->f4 = b->f240;
        ParticlePool_Free(s->prev);
        s->prev = s->cur;
    } else {
        Q *b = ParticlePool_Get(s->prev);
        s->f6 = s->f4 = b->f240;
        ParticlePool_Free(s->prev);
        s->prev = -1;
    }
    if (s->wait > 0) s->wait--;
}

}
