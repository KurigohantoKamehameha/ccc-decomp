typedef struct E { char p[0x1B4]; float v; } E;
typedef struct O { char p[0xE0]; char list[4]; } O;
extern E *ParticleList_First(void *);
extern E *ParticleList_Next(void *);

float Emitter_GetMaxLife(O *o)
{
    float m = 0.0f;
    if (o) {
        void *l = o->list;
        E *e;
        for (e = ParticleList_First(l); e; e = ParticleList_Next(l)) {
            if (!(e->v <= m)) m = e->v;
        }
    }
    return m;
}
