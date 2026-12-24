struct Layout;
extern "C" int LayoutScript_FindPart(void *, int);
extern "C" int LayoutScript_SetPartPriority(void *, int, int);

extern "C" void LayoutScript_SetPartPriorityNamed(Layout *script, int name, int c)
{
    LayoutScript_SetPartPriority(script, LayoutScript_FindPart(script, name), c);
}
