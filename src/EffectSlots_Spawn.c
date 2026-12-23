typedef struct Slot { void *value; void *key; int f8, fC; } Slot;
extern Slot g_EffectSlots[1];
void *EffectSystem_Create(void *, int);
void *EffectSlots_IsEventEffect(void *);
int EffectSlots_Spawn(void *arg)
{
    void *key = EffectSystem_Create(arg, 1);
    int result = -1;
    int i;
    Slot *slot;
    for (i = 0, slot = g_EffectSlots; i < 36; ++i, ++slot) {
        if (slot->key == key) break;
        if (!slot->key) {
            slot->key = key;
            slot->value = EffectSlots_IsEventEffect(key);
            result = i;
            break;
        }
    }
    return result;
}
