typedef struct Node { struct Obj *obj; struct Node *next; } Node;
typedef struct Obj { char pad[0xEC]; unsigned int flags; char pad2[0x1DC - 0xF0]; int collisionData; void *collision; } Obj;
extern char *g_FieldObjLists[1];
int Collision_RayCast(void *, int, int, int, int, int, int);
int FieldObj_RayCast(int a, int b, int c, int d) {
    int i;
    for (i = 0; i < 4; i++) {
        Node *head = (Node *)(g_FieldObjLists[i] + 0x230);
        Node *n;
        for (n = head->next; n != (Node *)(g_FieldObjLists[i] + 0x230); n = n->next) {
            Obj *o = n->obj;
            if (o && !(o->flags & 0x10008) && o->collisionData && o->collision && Collision_RayCast(o->collision, a, b, 4, c, d, 0)) return 1;

        }
    }
    return 0;
}
