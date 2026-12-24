extern "C" int g_BattleBgmPath;
extern "C" char g_BattleBgmTableSize[];
extern "C" int g_BattleBgmTable;
extern "C" int File_Load(int, int, void *, int, int, int);

extern "C" int BattleBgm_LoadTable(void)
{
    int result = File_Load(g_BattleBgmPath, 0, (&g_BattleBgmTableSize), -1, 0, 0);
    g_BattleBgmTable = result;
    return 1;
}
