struct S1 { char pad0[0x980]; int f980; };
extern "C" int Actor_IsFollowDone(S1 *p0)
{
    if (!((p0->f980 & 1) != 0)) {
        return 1;
    }
    return (p0->f980 & 2);
}
