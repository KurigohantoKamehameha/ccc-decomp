typedef struct Ent { char pad[0x48]; int off; } Ent;
typedef struct Hdr { char pad[8]; int count; int ents; unsigned int flags; } Hdr;
typedef struct Obj { char pad[0x1C]; Hdr *h; } Obj;
void UvAnimData_Relocate(Obj *o)
{
    if (!(o->h->flags & 1)) {
        Ent *e;
        int i;
        int p = 0;
        if (o->h->ents) p = o->h->ents + (int)&o->h->ents;
        o->h->ents = p;
        e = (Ent *)o->h->ents;
        for (i = 0; i < o->h->count; i++) {
            int q = 0;
            if (e[i].off) q = e[i].off + (int)&e[i].off;
            e[i].off = q;
        }
        o->h->flags |= 1;
    }
}
