extern "C" int LayoutScript_FindPart(void*, int, int, int);
extern "C" int LayoutScript_GetPartPriority(void*, int);
extern "C" int LayoutScript_GetPartPriorityNamed(void *a, int b, int c, int d)
{
    return LayoutScript_GetPartPriority(a, LayoutScript_FindPart(a, b, c, d));
}
