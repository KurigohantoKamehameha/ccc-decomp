struct U {
    unsigned f;
};
extern "C" struct U *LayoutScript_GetPart(void *, void *);

extern "C" bool LayoutScript_ShowPart(void *script, void *part, bool on)
{
    struct U *u = LayoutScript_GetPart(script, part);
    if (!u)
        return false;
    if (on == true)
        u->f &= ~4;
    else
        u->f |= 4;
    return true;
}
