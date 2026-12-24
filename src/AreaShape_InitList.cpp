extern "C" char g_AreaShapeList[];
extern "C" int DList_Init(void *);

extern "C" int AreaShape_InitList(void)
{
    return DList_Init(g_AreaShapeList);
}
