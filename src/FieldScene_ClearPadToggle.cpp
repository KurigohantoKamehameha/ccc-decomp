struct S {
    char pad[0x1F1];
    unsigned char padToggle;
};

extern "C" void FieldScene_ClearPadToggle(S *s)
{
    s->padToggle = 0;
}
