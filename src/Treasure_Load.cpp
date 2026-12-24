extern "C" int g_TreasureTable;
extern "C" int File_Load(int, int, int, int, int, int);

extern "C" int Treasure_Load(int p0)
{
    int r0 = File_Load(p0, 0, 0, -1, 0, 0);
    g_TreasureTable = r0;
    return r0;
}
