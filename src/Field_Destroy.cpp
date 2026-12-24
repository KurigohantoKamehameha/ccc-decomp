extern "C" int FieldScene_Destroy();

extern "C" int Field_Destroy(void)
{
    return FieldScene_Destroy();
}
