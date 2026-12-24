extern "C" int FieldScene_Destroy(int);

extern "C" void FieldScene_Close(int a)
{
    FieldScene_Destroy(a);
}
