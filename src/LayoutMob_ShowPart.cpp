struct U { unsigned f; };
extern "C" struct U *LayoutMob_GetPart(void *, void *);
extern "C" bool LayoutMob_ShowPart(void *a, void *b, bool on)
{
    struct U *u = LayoutMob_GetPart(a, b);
    if (!u) return false;
    if (on == true) u->f &= ~4;
    else u->f |= 4;
    return true;
}
