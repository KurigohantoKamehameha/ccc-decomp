struct S1 {
    char pad0[0x4];
    int entries;
    int count;
};

extern "C" int Mem_FreeHeap3(int);

extern "C" void CharaRotationList_Clear(void *p0Arg)
{
    S1 *p0 = (S1 *)p0Arg;
    if (!(p0->entries == 0)) {
        Mem_FreeHeap3(p0->entries);
        p0->entries = 0;
    }
    p0->count = 0;
}
