typedef struct Item { int f[0x250 / 4]; } Item;
typedef struct Mgr { Item *items; int cap; int count; int last; } Mgr;
extern Mgr D_08AF08E8;
void Slot_ClearNoFail_089498A8(Item *);
void ParticlePool_FreeIndex(int i)
{
    if (i >= 0 && i < D_08AF08E8.cap) {
        D_08AF08E8.last = i;
        Slot_ClearNoFail_089498A8(&D_08AF08E8.items[i]);
        if (D_08AF08E8.count > 0) D_08AF08E8.count--;
    }
}
