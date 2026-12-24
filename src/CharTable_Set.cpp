struct S1;
struct S2;

struct S1 {
    int value;
};

struct S2 {
    int value;
};

extern "C" S2 *CharTable_GetSlot(int, int, int);

extern "C" int CharTable_Set(int p0, char **p1Arg, int p2, int p3)
{
    S1 *p1 = (S1 *)p1Arg;
    S2 *r0 = CharTable_GetSlot(p0, p2, p3);
    if (r0 == 0) {
        return 0;
    }
    r0->value = p1->value;
    return 0x1;
}
