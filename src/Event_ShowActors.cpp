struct H { int v; H() : v(-1) {} };
struct Actor { char p[0x40]; int f40; };
extern "C" Actor *Actor_FindByKind(int);
struct O { char p[0x88]; H ids[20]; int n; };
extern "C" void Event_ShowActors(O *o)
{
    int i;
    for (i = 0; i < o->n; i++) {
        if (o->ids[i].v >= 0) {
            Actor *a = Actor_FindByKind(o->ids[i].v);
            a->f40 = a->f40 & ~0x4000;
        }
        o->ids[i] = H();
    }
    o->n = 0;
}
