typedef struct P { int a; int b; } P;
typedef struct O { char pad[8]; P *pairs; void **items; void **objs; char pad1[0x1E - 0x14]; unsigned char npairs; unsigned char nitems; unsigned char nobjs; } O;
void EffectHeap_Free(void *);
void EffectTexture_Delete(void *);
void EffectModel_Delete(void *);
void EffectPack_Clear(O *);
void Slot_StopById(O *);
void EffectPack_Release(O *o)
{
    int i;
    for (i = 0; i < o->npairs; i++) EffectHeap_Free(&o->pairs[i]);
    o->pairs = 0;
    for (i = o->nitems - 1; i >= 0; i--) {
        EffectTexture_Delete(o->items[i]);
        o->items[i] = 0;
    }
    EffectHeap_Free(o->items);
    o->items = 0;
    for (i = o->nobjs - 1; i >= 0; i--) {
        EffectModel_Delete(o->objs[i]);
        o->objs[i] = 0;
    }
    EffectHeap_Free(o->objs);
    o->objs = 0;
    EffectPack_Clear(o);
    Slot_StopById(o);
}
