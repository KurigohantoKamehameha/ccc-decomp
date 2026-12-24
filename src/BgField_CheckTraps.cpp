extern "C" void *BgField_Get(void);
extern "C" void BgField_CheckTrapsAt(void *, int, float);

extern "C" void BgField_CheckTraps(int a)
{
    void *t = BgField_Get();
    if (t)
        BgField_CheckTrapsAt(t, a, 4.0f);
}
