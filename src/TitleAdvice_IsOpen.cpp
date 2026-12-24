extern "C" int g_TitleAdvice;

extern "C" int TitleAdvice_IsOpen(void)
{
    return g_TitleAdvice != 0;
}
