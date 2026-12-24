extern "C" void *BgField_Get(void);
extern "C" void BgField_UpdatePartFades(void *, int, float);

extern "C" void BgField_UpdateCurrentVisibility(void *a)
{
    void *t = BgField_Get();
    if (t)
        BgField_UpdatePartFades(t, (int)a, 4.0f);
}
