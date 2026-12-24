extern "C" int FieldScene_Destroy();

extern "C" void FieldScene_Close(int a)
{
    FieldScene_Destroy();
}
