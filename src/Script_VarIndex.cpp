struct Script;
extern "C" int Script_VarIndex(Script *script, int i)
{
    if (i >= 0x7FFFFF00)
        i -= 0x7FFFFF00;
    return i;
}
