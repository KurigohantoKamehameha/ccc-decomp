extern "C" int Script_VarIndex(void *s, int i)
{
    if (i >= 0x7FFFFF00)
        i -= 0x7FFFFF00;
    return i;
}
