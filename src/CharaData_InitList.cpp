extern "C" char g_CharaDataList[];
extern "C" int DList_Init(void *);

extern "C" int CharaData_InitList(void)
{
    return DList_Init(g_CharaDataList);
}
