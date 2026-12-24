struct S {
    char pad[0x34];
    unsigned char v;
};

extern "C" void Battle_RequestDelete(void *sArg)
{
    S *s = (S *)sArg;
    s->v = 1;
}
