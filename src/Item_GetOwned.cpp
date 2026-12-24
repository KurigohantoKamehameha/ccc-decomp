struct ItemParam;
struct S1 {
    int value;
};

extern "C" int Item_GetOwnedInCategory(int, int);

extern "C" int Item_GetOwned(int p0, const ItemParam **itemParam, int *arg2)
{
    S1 *p1 = (S1 *)itemParam;
    int result = Item_GetOwnedInCategory(p0, 2);
    if (result == 0) {
        return 0;
    }
    p1->value = result;
    return 1;
}
