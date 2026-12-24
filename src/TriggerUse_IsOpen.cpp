extern "C" int g_TriggerUse;

extern "C" int TriggerUse_IsOpen(void)
{
    return g_TriggerUse != 0;
}
