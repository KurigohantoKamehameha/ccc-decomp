struct S1;

struct S1 {
    char pad0[0x8];
    int data;
};

extern "C" int ListLink_Ctor();

extern "C" void *ListLink_Init(S1 *p0)
{
    ListLink_Ctor();
    p0->data = 0;
    return p0;
}
