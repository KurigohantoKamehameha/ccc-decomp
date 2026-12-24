struct S { char pad[0x280]; unsigned int v; };
extern "C" void func_08810A1C(S *s)
{
    s->v &= ~1;
}
