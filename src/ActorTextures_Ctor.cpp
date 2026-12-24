struct S1 { char pad0[0x10]; int f10; int f14; int f18; int f1C; };
extern "C" int TexBankEntry_Reset(S1*);
extern "C" void *ActorTextures_Ctor(S1 *p0)
{
    p0->f10 = -1;
    p0->f14 = -1;
    p0->f18 = -1;
    p0->f1C = 0;
    TexBankEntry_Reset(p0);
    return p0;
}
