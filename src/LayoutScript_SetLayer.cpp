struct S1 {
    char pad0[0xD0];
    int layer;
};

extern "C" void LayoutScript_SetLayer(S1 *p0, int p1)
{
    if (p0 != 0) {
        p0->layer = p1;
        return;
    }
}
