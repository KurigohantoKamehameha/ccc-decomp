struct P { void *a; void *b; void *c; bool Ready() const { return a && b && c; } };
struct Ent {
    int id; P *p; float f; int g;
    Ent() : id(-1), p(0), f(-1.0f), g(-1) {}
};
extern "C" Ent g_EffectSlots[0x24];
extern "C" void EffectSlots_RemoveFinished(void)
{
    Ent *e;
    int i;
    for (i = 0, e = g_EffectSlots; i < 0x24; i++, e++) {
        if (e->p && !e->p->Ready()) *e = Ent();
    }
}
