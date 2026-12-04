typedef struct Slot { void *value; void *key; int f8, fC; } Slot;
extern Slot D_08B6CB00[1];
void *func_089566C4(void *, int);
void *func_0895A574(void *);
int func_0895A5C0(void *arg)
{
    void *key = func_089566C4(arg, 1);
    int result = -1;
    int i;
    Slot *slot;
    for (i = 0, slot = D_08B6CB00; i < 36; ++i, ++slot) {
        if (slot->key == key) break;
        if (!slot->key) {
            slot->key = key;
            slot->value = func_0895A574(key);
            result = i;
            break;
        }
    }
    return result;
}
