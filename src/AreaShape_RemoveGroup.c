typedef struct Q { char pad[0xEC]; unsigned int flags; } Q;
typedef struct P { char pad[8]; Q *q; } P;
P *AreaShape_FindByGroup(void *, int);
void AreaShape_Delete(P *);
int AreaShape_RemoveGroup(void *a, int k)
{
    P *p = AreaShape_FindByGroup(a, k);
    if (p) {
        if (k) p->q->flags |= 0x40020; else p->q->flags |= 0x200020;
        AreaShape_Delete(p);
        return 1;
    }
    return 0;
}
