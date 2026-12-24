extern "C" int g_TextNumberVars[];

extern "C" void Text_SetNumberVar(int i, int v)
{
    g_TextNumberVars[i] = v;
}
