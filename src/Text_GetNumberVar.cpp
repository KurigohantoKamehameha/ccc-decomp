extern "C" int g_TextNumberVars[];

extern "C" int Text_GetNumberVar(int i)
{
    return g_TextNumberVars[i];
}
