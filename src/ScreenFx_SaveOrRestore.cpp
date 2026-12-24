extern "C" int FieldScreen_SaveOrRestore(int);

extern "C" void ScreenFx_SaveOrRestore(int p0)
{
    FieldScreen_SaveOrRestore((p0 & 0xFF));
}
