struct S {
    char pad[0x34];
    unsigned char v;
};

extern "C" void Battle_RequestDelete(S *s)
{
    s->v = 1;
}
