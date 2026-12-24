extern "C" int g_IfModel;

extern "C" int IfModel_IsOpen(void)
{
    return g_IfModel != 0;
}
