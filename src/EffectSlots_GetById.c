typedef struct Obj { char pad[0x160]; int key; } Obj;
typedef struct Slot { int f0; Obj *obj; int f8, fC; } Slot;
extern Slot g_EffectSlots[0x24];
Obj *EffectSlots_GetById(int key, int n)
{
    int k = 0;
    Obj *r = 0;
    int i;
    for (i = 0; i < 0x24; i++) {
        Obj *o = g_EffectSlots[i].obj;
        if (o == 0) continue;
        if (o->key != key) continue;
        if (k == n) {
            r = o;
            break;
        }
        k++;
    }
    return r;
}
