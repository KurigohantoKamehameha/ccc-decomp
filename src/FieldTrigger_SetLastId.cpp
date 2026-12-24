extern "C" int g_TriggerLastId;

extern "C" void FieldTrigger_SetLastId(int x)
{
    g_TriggerLastId = x;
}
