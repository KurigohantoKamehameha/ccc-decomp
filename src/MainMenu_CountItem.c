typedef struct { int kind, id; } Item;
extern int Item_CountOwnedInCategory(int);
extern Item *Item_GetOwnedInCategory(int, int, int *);
int MainMenu_CountItem(void *s, int kind, int id)
{
    int n = 0, count = Item_CountOwnedInCategory(2), i;
    for (i = 0; i < count; i++) {
        int owned = 0;
        Item *item = Item_GetOwnedInCategory(i, 2, &owned);
        if (item && owned > 0 && item->kind == kind && item->id == id)
            n++;
    }
    return n;
}
