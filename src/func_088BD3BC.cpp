struct Item {
    int kind;
    int id;
};
extern "C" int Item_CountOwnedInCategory(int);
extern "C" Item *func_08804A78(int, int, int *);
extern "C" int func_08805340(int, int, int);

extern "C" int func_088BD3BC(int mode)
{
    int n = 0;
    int count = Item_CountOwnedInCategory(2);
    for (int i = 0; i < count; i++) {
        int extra = 0;
        Item *item = func_08804A78(i, 2, &extra);
        if (!item) continue;
        if (mode == 0) {
            if (func_08805340(item->kind, item->id, 0)) n++;
        } else if (mode == 1) {
            if (func_08805340(item->kind, item->id, 1)) n++;
        }
    }
    return n;
}
