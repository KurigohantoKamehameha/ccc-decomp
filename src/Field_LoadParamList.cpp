extern "C" char D_08A20200[];
extern "C" int g_FieldParamTable;
extern "C" int File_Load(void *, int, int, int, int, int);

extern "C" int Field_LoadParamList(void)
{
    int r0 = File_Load((&D_08A20200), 0, 0, -1, 0, 0);
    g_FieldParamTable = r0;
    return 0x1;
}
