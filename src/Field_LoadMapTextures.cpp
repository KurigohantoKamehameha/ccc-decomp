extern "C" void *BgField_Get(int, int, int, int);
extern "C" void BgField_LoadTextures(void *, int);

extern "C" void Field_LoadMapTextures(int a, int b, int c, int d)
{
    void *p = BgField_Get(a, b, c, d);
    if (p)
        BgField_LoadTextures(p, a);
}
