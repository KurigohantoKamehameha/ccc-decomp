struct S { char pad[0x30]; unsigned int v; };
extern "C" void ScrollBar_SetAdditive(S *s)
{
    s->v |= 0x100;
}
