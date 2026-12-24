extern "C" int StatusList_Destroy(int, int, int, int);

extern "C" void FieldStatus_Exit(int a, int b, int c, int d)
{
    StatusList_Destroy(a, b, c, d);
}
