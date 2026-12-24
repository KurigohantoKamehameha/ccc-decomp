extern "C" int StatusList_RemoveByKey(int, int, int, int);

extern "C" void FieldStatus_Remove(int a, int b, int c, int d)
{
    StatusList_RemoveByKey(a, b, c, d);
}
