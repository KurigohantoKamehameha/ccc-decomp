struct S1 { char pad0[0x4]; int f4; int f8; };
extern "C" int Mem_FreeHeap3(int);
extern "C" void CharaRotationList_Clear(S1 *p0)
{
    if (!(p0->f4 == 0)) {
        Mem_FreeHeap3(p0->f4);
        p0->f4 = 0;
    }
    p0->f8 = 0;
}
