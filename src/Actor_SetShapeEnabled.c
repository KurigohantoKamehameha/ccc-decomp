typedef struct O { char p[0x40]; unsigned int flags; } O;
extern unsigned int *AreaShape_FindByActor(O *);
void Actor_SetShapeEnabled(O *o, unsigned char off)
{
    unsigned int *p;
    if (off) {
        o->flags &= ~0x40000;
        p = AreaShape_FindByActor(o);
        if (p) *p &= ~1;
    } else {
        o->flags |= 0x40000;
        p = AreaShape_FindByActor(o);
        if (p) *p |= 1;
    }
}
