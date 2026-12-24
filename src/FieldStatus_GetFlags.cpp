extern "C" int StatusList_GetFlags();

extern "C" int FieldStatus_GetFlags(void)
{
    return StatusList_GetFlags();
}
