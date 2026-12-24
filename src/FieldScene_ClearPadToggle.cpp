struct FieldScene;
struct S {
    char pad[0x1F1];
    unsigned char padToggle;
};

extern "C" void FieldScene_ClearPadToggle(FieldScene *fieldScene)
{
    S *s = (S *)fieldScene;
    s->padToggle = 0;
}
