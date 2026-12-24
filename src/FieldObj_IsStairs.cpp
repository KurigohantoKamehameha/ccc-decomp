extern "C" char D_089BDB54[];
extern "C" int strcmp(int, void *);

extern "C" int FieldObj_IsStairs(int p0)
{
    if (p0 == 0) {
        return 0;
    }
    int r0 = strcmp((p0 + 288), (&D_089BDB54));
    if (r0 != 0) {
        return 0;
    }
    return 0x1;
}
