extern "C" int GfxCmd_FlushBack(int, int, int, int);

extern "C" int PrimTask_Draw(int a, int b, int c, int d)
{
    return GfxCmd_FlushBack(a, b, c, d);
}
