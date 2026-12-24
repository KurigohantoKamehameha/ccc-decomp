extern "C" int LayoutScript_FindPart(void *, int, int, int);
extern "C" int LayoutScript_GetPartPriority(void *, int);

extern "C" int LayoutScript_GetPartPriorityNamed(void *script, int name, int c, int d)
{
    return LayoutScript_GetPartPriority(script, LayoutScript_FindPart(script, name, c, d));
}
