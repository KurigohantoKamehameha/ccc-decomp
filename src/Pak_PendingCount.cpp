extern "C" char g_FileTaskList[];
extern "C" void DList_Count(void *);

extern "C" void Pak_PendingCount(void)
{
    DList_Count(g_FileTaskList);
}
