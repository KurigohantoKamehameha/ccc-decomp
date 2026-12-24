extern "C" int StatusList_Update();

extern "C" void FieldStatus_Update(void)
{
    StatusList_Update();
}
