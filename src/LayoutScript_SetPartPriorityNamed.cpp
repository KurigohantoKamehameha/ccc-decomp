extern "C" int LayoutScript_FindPart(void*, int);
extern "C" int LayoutScript_SetPartPriority(void*, int, int);
extern "C" int LayoutScript_SetPartPriorityNamed(void *a, int b, int c)
{
    return LayoutScript_SetPartPriority(a, LayoutScript_FindPart(a, b), c);
}
