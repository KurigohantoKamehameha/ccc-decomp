extern "C" int FieldScreen_SaveOrRestore(int);

extern "C" int ScreenFx_SaveOrRestore(int p0)
{
    int r0 = FieldScreen_SaveOrRestore((p0 & 0xFF));
    return r0;
}
