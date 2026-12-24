extern "C" char g_AreaShapeList[];
extern "C" int DList_Init(void *);

extern "C" void AreaShape_InitList(void)
{
    DList_Init(g_AreaShapeList);
}
