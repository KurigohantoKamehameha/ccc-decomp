extern "C" int StatusList_Create(int, int, int, int);

extern "C" void FieldStatus_Init(int a, int b, int c, int d)
{
    StatusList_Create(a, b, c, d);
}
