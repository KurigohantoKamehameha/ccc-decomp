extern "C" {
void *BgField_Get(void);
void BgField_StartModelFade(void *, int, int, float, float);

void BgField_StartCurrentModelFade(int a, int b, float x, float y)
{
    void *bg = BgField_Get();
    if (bg)
        BgField_StartModelFade(bg, a, b, x, y);
}
}
