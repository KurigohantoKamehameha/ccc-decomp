struct S1;

struct S1 {
    int leaveScript;
};

extern "C" int g_TriggerLeaveScript;
extern "C" int g_TriggerCurrent;

extern "C" int FieldTrigger_GetCurrentAndScript(S1 *p0)
{
    if (!(p0 == 0)) {
        p0->leaveScript = g_TriggerLeaveScript;
    }
    return g_TriggerCurrent;
}
