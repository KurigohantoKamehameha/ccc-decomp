struct S1 {
    int count;
};

extern "C" S1 *g_ItemTable;

extern "C" int Item_Count(void)
{
    return g_ItemTable->count;
}
