template<class T> struct R { T *p; R(T *q) : p(q) {} };
struct Ent { char pad[0x250]; };
struct G { Ent *list; int count; int busy; int cur; };
struct O { char pad[0x23E]; short slot; };
extern "C" G D_08AF08E8;
extern "C" void Slot_ClearNoFail_089498A8(Ent *);
extern "C" void ParticlePool_FreeParticle(O *o)
{
    int i = o->slot;
    R<G> r(&D_08AF08E8);
    D_08AF08E8.cur = i;
    Slot_ClearNoFail_089498A8(D_08AF08E8.list + i);
    if (r.p->busy > 0) r.p->busy--;
}
