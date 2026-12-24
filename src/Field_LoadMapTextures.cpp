extern "C" void *BgField_Get(int);
extern "C" void BgField_LoadTextures(void *, int);

extern "C" void Field_LoadMapTextures(int a)
{
    void *p = BgField_Get(a);
    if (p)
        BgField_LoadTextures(p, a);
}
