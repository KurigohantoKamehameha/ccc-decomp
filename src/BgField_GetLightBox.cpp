struct S {
    char pad[0xA0];
    int v;
};

extern "C" S *BgField_Get();

extern "C" int BgField_GetLightBox(void)
{
    S *p = BgField_Get();
    if (!p)
        return 0;
    return p->v;
}
