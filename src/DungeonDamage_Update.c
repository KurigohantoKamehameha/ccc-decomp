struct Layout { int flags; void *f4; };
struct Slot { struct Layout *f0; int f4; int f8; int fC; int f10; char pad[0x30 - 0x14]; };
struct Obj { char pad[0x50]; struct Slot slots[5]; };
void Mob_Update(struct Layout *);
void Mob_UpdateParts(void *, int, int, int);
void DungeonDamage_Update(struct Obj *o) {
    int i;
    for (i = 0; i < 5; i++) {
        if (o->slots[i].f10) {
            o->slots[i].f10--;
            if (o->slots[i].f10 != 0) continue;
            o->slots[i].f4 |= 2;
        }
        if ((o->slots[i].f4 & 3) == 3) {
            if (o->slots[i].f0->flags & 2) {
                o->slots[i].f4 = 0;
            } else {
                Mob_Update(o->slots[i].f0);
                Mob_UpdateParts(o->slots[i].f0->f4, 0, 0, 0);
            }
        }
    }
}
