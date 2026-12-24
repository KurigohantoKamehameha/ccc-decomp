extern "C" int CharaData_InitList(int, int, int, int);

extern "C" int Chara_InitDataList(int a, int b, int c, int d)
{
    return CharaData_InitList(a, b, c, d);
}
