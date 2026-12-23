typedef struct Item { char name[0xE0]; short id; char padE2[0xF0 - 0xE2]; } Item;
typedef struct List { int count; Item *items; } List;
typedef struct Obj { int f0; List *list; } Obj;
int Model_FindBoneIndex(Obj *o, int id)
{
    List *l = o->list;
    Item *items;
    int i;
    if (l == 0)
        return -1;
    items = l->items;
    i = 0;
    if (i < l->count) {
        Item *p = items;
        do {
            if (p->id == id)
                return i;
            ++i;
            ++p;
        } while (i < l->count);
    }
    return -1;
}
