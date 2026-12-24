struct Layout { int flags; void *layout; };
struct Slot { struct Layout *mob; int flags; int amount; int color; int delay; char pad[0x30 - 0x14]; };
struct Obj { char pad[0x50]; struct Slot slots[5]; };
void Mob_Update(struct Layout *);
void Mob_UpdateParts(void *, int, int, int);
void DungeonDamage_Update(struct Obj *o) {
    int i;
    for (i = 0; i < 5; i++) {
        if (o->slots[i].delay) {
            o->slots[i].delay--;
            if (o->slots[i].delay != 0) continue;
            o->slots[i].flags |= 2;
        }
        if ((o->slots[i].flags & 3) == 3) {
            if (o->slots[i].mob->flags & 2) {
                o->slots[i].flags = 0;
            } else {
                Mob_Update(o->slots[i].mob);
                Mob_UpdateParts(o->slots[i].mob->layout, 0, 0, 0);
            }
        }
    }
}
