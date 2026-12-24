struct S { char pad[0x980]; int v; };
extern "C" void Actor_ClearFollow(S *s)
{
    s->v = 0;
}
