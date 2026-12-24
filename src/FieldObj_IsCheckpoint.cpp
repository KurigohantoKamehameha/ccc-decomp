extern "C" char D_089BDA78[];
extern "C" int strcmp(int, void *);

extern "C" int FieldObj_IsCheckpoint(int p0)
{
    if (p0 == 0) {
        return 0;
    }
    int r0 = strcmp((p0 + 288), (&D_089BDA78));
    if (r0 != 0) {
        return 0;
    }
    return 0x1;
}
