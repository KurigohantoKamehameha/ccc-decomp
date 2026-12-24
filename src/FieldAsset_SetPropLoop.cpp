extern "C" int PropTable_SetModelLoop(int, int);

extern "C" void FieldAsset_SetPropLoop(int a, int b)
{
    PropTable_SetModelLoop(a, b);
}
