struct DesignMarker;
extern "C" char g_AreaShapeList[];
extern "C" int AreaShape_New();
extern "C" int DList_InsertBefore(void *, int);

extern "C" void AreaShape_Add(DesignMarker *designMarker)
{
    int r0 = AreaShape_New();
    DList_InsertBefore((&g_AreaShapeList), (r0 + 16));
}
