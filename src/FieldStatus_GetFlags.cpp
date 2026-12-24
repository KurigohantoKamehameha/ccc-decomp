extern "C" int StatusList_GetFlags(int, int, int, int);

extern "C" int FieldStatus_GetFlags(int a, int b, int c, int d)
{
    return StatusList_GetFlags(a, b, c, d);
}
