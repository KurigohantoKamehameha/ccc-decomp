extern "C" int StatusList_RemoveByKey(int);

extern "C" void FieldStatus_Remove(int a)
{
    StatusList_RemoveByKey(a);
}
