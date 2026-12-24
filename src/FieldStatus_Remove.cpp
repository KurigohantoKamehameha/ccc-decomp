extern "C" int StatusList_RemoveByKey(int, int, int, int);

extern "C" int FieldStatus_Remove(int a, int b, int c, int d)
{
    return StatusList_RemoveByKey(a, b, c, d);
}
