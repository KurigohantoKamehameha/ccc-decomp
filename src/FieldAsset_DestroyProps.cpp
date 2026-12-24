extern "C" int PropTable_Destroy(int, int, int, int);

extern "C" int FieldAsset_DestroyProps(int a, int b, int c, int d)
{
    return PropTable_Destroy(a, b, c, d);
}
