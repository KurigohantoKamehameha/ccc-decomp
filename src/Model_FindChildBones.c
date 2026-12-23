typedef struct Ent { char pad[0xA0]; int link; char pad2[0x3C]; short id; char pad3[0xE]; } Ent;
typedef struct List { int n; Ent *ent; } List;
typedef struct Obj { int pad; List *list; } Obj;
typedef struct Hit { Ent *e; int i; } Hit;
int Model_FindChildBones(Obj *o, Ent *e, Hit *out, int *cnt)
{
    List *l;
    Ent *ents;
    int n, i;
    *cnt = 0;
    l = o->list;
    ents = l->ent;
    n = l->n;
    if (ents == 0) return 0;
    if (n <= 0 || n >= 0x100) return 0;
    for (i = 0; i < n; i++) {
        if (ents[i].link >= 0 && ents[ents[i].link].id == e->id) {
            out[*cnt].e = &ents[i];
            out[*cnt].i = i;
            (*cnt)++;
        }
    }
    return *cnt > 0;
}
