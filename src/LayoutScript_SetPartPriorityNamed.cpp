extern "C" int LayoutScript_FindPart(void *, int);
extern "C" int LayoutScript_SetPartPriority(void *, int, int);

extern "C" int LayoutScript_SetPartPriorityNamed(void *script, int name, int c)
{
    return LayoutScript_SetPartPriority(script, LayoutScript_FindPart(script, name), c);
}
