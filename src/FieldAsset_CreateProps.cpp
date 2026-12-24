extern "C" int PropTable_Create(int, int, int, int);

extern "C" void FieldAsset_CreateProps(int a, int b, int c, int d)
{
    PropTable_Create(a, b, c, d);
}
