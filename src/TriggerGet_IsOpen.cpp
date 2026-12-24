extern "C" int g_TriggerGet;

extern "C" int TriggerGet_IsOpen(void)
{
    return g_TriggerGet != 0;
}
