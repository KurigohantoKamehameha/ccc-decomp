extern "C" int PropTable_Destroy(int, int, int, int);

extern "C" void FieldAsset_DestroyProps(int a, int b, int c, int d)
{
    PropTable_Destroy(a, b, c, d);
}
