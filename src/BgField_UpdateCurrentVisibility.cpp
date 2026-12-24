extern "C" void *BgField_Get(void);
extern "C" void BgField_UpdatePartFades(void *, int, float);

extern "C" void BgField_UpdateCurrentVisibility(int a)
{
    void *t = BgField_Get();
    if (t)
        BgField_UpdatePartFades(t, a, 4.0f);
}
