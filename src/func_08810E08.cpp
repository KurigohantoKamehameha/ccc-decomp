struct S { char pad[0x238]; unsigned int v; };
extern "C" void func_08810E08(S *s)
{
    s->v |= 0x40;
}
