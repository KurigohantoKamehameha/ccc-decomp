struct S1 { int f0[1]; };
extern "C" S1 g_ServantClassNames;
extern "C" int CharaId_GetClass();
extern "C" int CharaId_GetClassName(void)
{
    int result = CharaId_GetClass();
    if (result == -1) {
        return 0;
    }
    return g_ServantClassNames.f0[result];
}
