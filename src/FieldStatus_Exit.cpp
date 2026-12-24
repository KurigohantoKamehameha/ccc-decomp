extern "C" int StatusList_Destroy(int, int, int, int);

extern "C" int FieldStatus_Exit(int a, int b, int c, int d)
{
    return StatusList_Destroy(a, b, c, d);
}
