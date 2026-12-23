struct Obj { char pad[0x160]; int id; };
struct Slot { int f0; Obj *obj; int f8[2]; };
struct Count { int v; };
extern "C" Slot g_EffectSlots[0x24];
extern "C" int EffectSlots_CountById(int id)
{
    int n = 0;
    for (int i = 0; i < 0x24; i++) {
        if (g_EffectSlots[i].obj && g_EffectSlots[i].obj->id == id)
            n++;
    }
    Count c;
    c.v = n;
    return c.v;
}
