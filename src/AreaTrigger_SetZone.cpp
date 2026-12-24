extern "C" int g_TriggerZone;

extern "C" void AreaTrigger_SetZone(int x, int arg1, int arg2, int arg3)
{
    g_TriggerZone = x;
}
