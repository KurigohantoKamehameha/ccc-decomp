typedef struct FieldObject {
    char pad0[0xE8];
    int id;
    unsigned int flags;
} FieldObject;

typedef struct Node {
    FieldObject *obj;
    struct Node *next;
} Node;

typedef struct Area {
    char pad0[0x230];
    Node head;
} Area;

extern Area *g_FieldObjLists[4];

FieldObject *FieldObj_FindByFlags(unsigned int mask, int id)
{
    int i;
    for (i = 0; i < 4; ++i) {
        Node *head = &g_FieldObjLists[i]->head;
        Node *n = head->next;
        while (n != head) {
            FieldObject *obj = n->obj;
            n = n->next;
            if ((obj->flags & mask) != 0 && obj->id == id) return obj;
        }
    }
    return 0;
}
