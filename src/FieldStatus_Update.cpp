extern "C" int StatusList_Update(int, int, int, int);

extern "C" void FieldStatus_Update(int a, int b, int c, int d)
{
    StatusList_Update(a, b, c, d);
}
