struct S {
    char pad[0x14B7];
    char v[4];
};

extern "C" void Flag_Set(void *);

extern "C" void Flag_SetObject(S *s)
{
    Flag_Set(s->v);
}
