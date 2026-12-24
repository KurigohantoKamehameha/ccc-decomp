extern "C" unsigned int g_SvtSelect;

extern "C" int SvtSelect_IsDone(void)
{
    return g_SvtSelect < 1;
}
