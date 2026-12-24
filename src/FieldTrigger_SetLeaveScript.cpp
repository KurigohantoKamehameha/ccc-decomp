extern "C" int g_TriggerLeaveScript;

extern "C" void FieldTrigger_SetLeaveScript(int x)
{
    g_TriggerLeaveScript = x;
}
