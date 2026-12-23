struct Inner { char pad[0xD5]; char fD5; };
struct Arg1 { struct Inner *f0; };
struct S1 { char pad[6]; short f6; short f8; unsigned short fA; };
struct S2 { char pad[0x240]; short f240; };
int ParticlePool_New(struct Arg1 *);
struct S2 *ParticlePool_Get(int);
void ParticleList_Spawn(struct S1 *s1, struct Arg1 *s0) {
    int id = ParticlePool_New(s0);
    if (id < 0) return;
    ParticlePool_Get(id);
    if (s1->f6 >= 0) {
        struct S2 *x = ParticlePool_Get(s1->f8);
        { short v = id; x->f240 = v; }
        s1->f8 = id;
    } else {
        s1->f6 = id;
        s1->f8 = id;
    }
    s1->fA++;
    if (s0->f0) {
        s0->f0->fD5 |= 0x20;
    }
}
