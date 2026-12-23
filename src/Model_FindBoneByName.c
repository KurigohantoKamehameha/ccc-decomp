typedef struct Item { char name[0xE0]; short id; char padE2[0xF0 - 0xE2]; } Item;
typedef struct List { int count; Item *items; } List;
typedef struct Obj { int f0; List *list; } Obj;
int strcmp(const char *a, const char *b);
int Model_FindBoneByName(Obj *o, const char *name)
{
    Item *items = o->list->items;
    int i = 0;
    if (i < o->list->count) {
        Item *p = items + i;
        do {
            if (strcmp(p->name, name) == 0)
                return i;
            ++i;
            ++p;
        } while (i < o->list->count);
    }
    return -1;
}
