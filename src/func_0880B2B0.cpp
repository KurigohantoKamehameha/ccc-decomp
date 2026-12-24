struct S { char pad[0x8D0]; char v[4]; };
extern "C" void func_0880F78C(void*);
extern "C" void func_0880B2B0(S *s)
{
    func_0880F78C(s->v);
}
