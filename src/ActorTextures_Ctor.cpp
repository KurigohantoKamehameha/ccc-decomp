struct S1 { char pad0[0x10]; int current; int part1; int part2; int mode; };
extern "C" int TexBankEntry_Reset(S1*);
extern "C" void *ActorTextures_Ctor(S1 *p0)
{
    p0->current = -1;
    p0->part1 = -1;
    p0->part2 = -1;
    p0->mode = 0;
    TexBankEntry_Reset(p0);
    return p0;
}
