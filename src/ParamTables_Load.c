extern char D_089AFFDC[1], D_089AFFFC[1], D_089B001C[1], D_089B0038[1], D_089B0054[1];
extern char D_089B0070[1], D_089B008C[1], D_089B00A8[1], D_089B00C4[1], D_089B00E0[1];
extern char *g_ServantParamTbl, *g_MasterParamTbl, *g_EnemyParamTbl, *g_AtkDataTbl;
extern char *g_EnemyAtkTbl, *g_MySvtSkillTbl, *g_ServantAtkTbl, *g_SkillDataTbl;
extern char *g_ChaDataText, *D_08A28384;
extern unsigned int D_08A28388;
extern char *D_08A2D604[1];
extern void *File_Load(const char *path, int mode, unsigned int *size, int heap, void *buffer, int flags);

void ParamTables_Load(void)
{
    g_ServantParamTbl = File_Load(D_089AFFDC, 0, 0, -1, 0, 0);
    g_MasterParamTbl = File_Load(D_089AFFFC, 0, 0, -1, 0, 0);
    g_EnemyParamTbl = File_Load(D_089B001C, 0, 0, -1, 0, 0);
    g_AtkDataTbl = File_Load(D_089B0038, 0, 0, -1, 0, 0);
    g_EnemyAtkTbl = File_Load(D_089B0054, 0, 0, -1, 0, 0);
    g_MySvtSkillTbl = File_Load(D_089B0070, 0, 0, -1, 0, 0);
    g_ServantAtkTbl = File_Load(D_089B008C, 0, 0, -1, 0, 0);
    g_SkillDataTbl = File_Load(D_089B00A8, 0, 0, -1, 0, 0);
    g_ChaDataText = File_Load(D_089B00C4, 0, 0, -1, 0, 0);

    unsigned int size = 0;
    D_08A28384 = File_Load(D_089B00E0, 0, &size, -1, 0, 0);
    D_08A28388 = size >> 3;
    int index = 0;
    char *table = g_MySvtSkillTbl;
    char *entry = table + index * 0xA8;
    do {
        D_08A2D604[index] = entry;
        entry += 0xA8;
        ++index;
    } while (index < 26);
}
