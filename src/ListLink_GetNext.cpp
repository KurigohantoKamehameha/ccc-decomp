struct S {
    char pad[0x4];
    int v;
};

extern "C" int ListLink_GetNext(S *s)
{
    return s->v;
}
