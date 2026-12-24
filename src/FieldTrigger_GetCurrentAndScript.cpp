struct Vec3WA;
struct S1;

struct S1 {
    int leaveScript;
};

extern "C" int g_TriggerLeaveScript;
extern "C" int g_TriggerCurrent;

extern "C" int FieldTrigger_GetCurrentAndScript(Vec3WA *p0Arg)
{
    S1 *p0 = (S1 *)p0Arg;
    if (!(p0 == 0)) {
        p0->leaveScript = g_TriggerLeaveScript;
    }
    return g_TriggerCurrent;
}
