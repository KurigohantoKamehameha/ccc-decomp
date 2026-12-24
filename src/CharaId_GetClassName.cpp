struct S1 {
    int names[1];
};

extern "C" S1 g_ServantClassNames;
extern "C" int CharaId_GetClass();

extern "C" int CharaId_GetClassName(int arg0)
{
    int result = CharaId_GetClass();
    if (result == -1) {
        return 0;
    }
    return g_ServantClassNames.names[result];
}
