struct S {
    char pad[0x4];
    int v;
};

extern "C" int ListLink_GetNext(void *sArg)
{
    S *s = (S *)sArg;
    return s->v;
}
