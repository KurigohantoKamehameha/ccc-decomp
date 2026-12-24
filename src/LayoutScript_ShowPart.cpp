struct U { unsigned f; };
extern "C" struct U *LayoutScript_GetPart(void *, void *);
extern "C" bool LayoutScript_ShowPart(void *a, void *b, bool on)
{
    struct U *u = LayoutScript_GetPart(a, b);
    if (!u) return false;
    if (on == true) u->f &= ~4;
    else u->f |= 4;
    return true;
}
