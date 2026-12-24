extern "C" int StatusList_Destroy();

extern "C" void FieldStatus_Exit(void)
{
    StatusList_Destroy();
}
