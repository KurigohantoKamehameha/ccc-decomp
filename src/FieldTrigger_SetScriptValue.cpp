extern "C" int g_TriggerScriptValue;

extern "C" void FieldTrigger_SetScriptValue(int x)
{
    g_TriggerScriptValue = x;
}
