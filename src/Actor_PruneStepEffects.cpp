struct P { int a, b, c; };
struct Ref { P *p; Ref() : p(0) {} };
struct O { char pad[0x1BE4]; Ref r[8]; };
static inline bool Ok(P *p) { return p->a && p->b && p->c; }
extern "C" void Actor_PruneStepEffects(O *o)
{
    int i;
    for (i = 0; i < 8; i++) {
        if (o->r[i].p && !Ok(o->r[i].p))
            o->r[i] = Ref();
    }
}
