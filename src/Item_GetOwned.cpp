struct S1 {
    int value;
};

extern "C" int Item_GetOwnedInCategory(int, int);

extern "C" int Item_GetOwned(int p0, S1 *p1)
{
    int result = Item_GetOwnedInCategory(p0, 2);
    if (result == 0) {
        return 0;
    }
    p1->value = result;
    return 1;
}
