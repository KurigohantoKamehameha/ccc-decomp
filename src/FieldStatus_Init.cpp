extern "C" int StatusList_Create(int, int, int, int);

extern "C" int FieldStatus_Init(int a, int b, int c, int d)
{
    return StatusList_Create(a, b, c, d);
}
