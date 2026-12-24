extern "C" int PropTable_SetModelLoop(int, int, int, int);

extern "C" void FieldAsset_SetPropLoop(int a, int b, int c, int d)
{
    PropTable_SetModelLoop(a, b, c, d);
}
