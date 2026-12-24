struct S1;

struct S1 {
    char pad0[0x8];
    int data;
};

extern "C" int ListLink_Ctor();

extern "C" void *ListLink_Init(void *p0Arg)
{
    S1 *p0 = (S1 *)p0Arg;
    ListLink_Ctor();
    p0->data = 0;
    return p0;
}
