extern "C" int PropTable_Get();
extern "C" int FieldModel_SetPaletteAnim(int, int, int, int, int, int, float);

extern "C" void FieldAsset_SetPropColor(int p0, int p1, int p2, int p3, int p4, int p5, float x0)
{
    int r0 = PropTable_Get();
    if (r0 == 0) {
        return;
    }
    FieldModel_SetPaletteAnim(r0, p1, p2, p3, p4, p5, x0);
    return;
}
