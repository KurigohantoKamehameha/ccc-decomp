extern "C" int Item_GetOwnedInCategory(int, int);

extern "C" int ItemMenu_GetItemAt(int p0, int p1, int *arg2)
{
    int result = Item_GetOwnedInCategory(p1, 2);
    return result;
}
