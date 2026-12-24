extern "C" char g_AreaShapeList[];
extern "C" int AreaShape_New();
extern "C" int DList_InsertBefore(void *, int);

extern "C" int AreaShape_Add(void)
{
    int r0 = AreaShape_New();
    int r1 = DList_InsertBefore((&g_AreaShapeList), (r0 + 16));
    return r1;
}
