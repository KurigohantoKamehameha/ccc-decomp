struct Obj { char pad[0x160]; int id; };
struct Slot { int f0; Obj *obj; int f8[2]; };
struct Count { int v; };
extern "C" Slot D_08B6CB00[0x24];
extern "C" int EffectSlots_CountById(int id)
{
    int n = 0;
    for (int i = 0; i < 0x24; i++) {
        if (D_08B6CB00[i].obj && D_08B6CB00[i].obj->id == id)
            n++;
    }
    Count c;
    c.v = n;
    return c.v;
}
