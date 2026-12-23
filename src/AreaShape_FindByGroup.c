typedef struct Node { struct Obj *obj; struct Node *next; } Node;
typedef struct Obj { char pad[0xEC]; unsigned int flags; } Obj;
typedef struct Sub2 { char pad[0x28]; int f28; } Sub2;
typedef struct Sub { int f0; Sub2 *f4; } Sub;
extern char *g_FieldObjLists[4];
Sub *AreaShape_FindByFieldObj(Obj *);
Sub *AreaShape_FindByGroup(int id) {
    int i;
    Sub *s = 0;
    for (i = 0; i < 4; i++) {
        Node *n = (Node *)(g_FieldObjLists[i] + 0x230);
        n = n->next;
        while (n != (Node *)(g_FieldObjLists[i] + 0x230)) {
            Obj *o = n->obj;
            n = n->next;
            if (o->flags & 0x1000) {
                s = AreaShape_FindByFieldObj(o);
                if (s && (s->f4->f28 >> 16) == id) return s;
            }
        }
    }
    return 0;
}
