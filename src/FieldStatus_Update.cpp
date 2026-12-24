extern "C" int StatusList_Update(int, int, int, int);

extern "C" int FieldStatus_Update(int a, int b, int c, int d)
{
    return StatusList_Update(a, b, c, d);
}
