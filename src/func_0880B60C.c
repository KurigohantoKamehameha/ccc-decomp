typedef struct O { char p[0x40]; unsigned int flags; } O;
extern unsigned int *func_088DB334(O *);
void func_0880B60C(O *o, unsigned char off)
{
    unsigned int *p;
    if (off) {
        o->flags &= ~0x40000;
        p = func_088DB334(o);
        if (p) *p &= ~1;
    } else {
        o->flags |= 0x40000;
        p = func_088DB334(o);
        if (p) *p |= 1;
    }
}
