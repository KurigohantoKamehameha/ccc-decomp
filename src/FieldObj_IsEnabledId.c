typedef struct Item { char pad[0xE8]; int id; unsigned flags; } Item;
typedef struct Node { Item *value; struct Node *next; } Node;
typedef struct Area { char pad[0x230]; Node head; } Area;
extern Area *g_FieldObjLists[];
int FieldObj_IsEnabledId(int id)
{
    Area **area;
    int i;
    for (i = 0, area = g_FieldObjLists; i < 4; ++i, ++area) {
        Node *head = &(*area)->head;
        Node *node;
        for (node = head->next; node != head; node = node->next) {
            Item *item = node->value;
            if (id == item->id && !(item->flags & 0x10000)) return 1;
        }
    }
    return 0;
}
