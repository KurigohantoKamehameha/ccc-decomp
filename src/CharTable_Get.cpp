struct S2;
struct S1;

struct S2 {
    int value;
};

struct S1 {
    int value;
};

extern "C" S1 *CharTable_FindSlot(int, int, int);

extern "C" int CharTable_Get(int p0, char **p1Arg, int p2, int p3)
{
    S2 *p1 = (S2 *)p1Arg;
    S1 *r0 = CharTable_FindSlot(p0, p2, p3);
    if (r0 == 0) {
        return 0;
    }
    p1->value = r0->value;
    return 0x1;
}
