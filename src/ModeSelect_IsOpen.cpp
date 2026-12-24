extern "C" int g_ModeSelect;

extern "C" int ModeSelect_IsOpen(void)
{
    return g_ModeSelect != 0;
}
