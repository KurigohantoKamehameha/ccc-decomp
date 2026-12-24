struct S1;

struct S1 {
    char pad0[0x30];
    int mode;
};

extern "C" void SaveDialog_SetupDelete(int p0, S1 *p1)
{
    p1->mode = 0x7;
}
