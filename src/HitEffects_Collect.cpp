struct S1 { int f0; char pad4[0x4]; int f8; int fC; char pad10[0x10]; int f20; char pad24[0x10]; int f34; char pad38[0x10]; int f48; char pad4C[0x10]; int f5C; char pad60[0x10]; int f70; char pad74[0x10]; int f84; };
extern "C" int BattleUnit_GetEffects(int, void*, void*, int, int);
extern "C" int HitEffects_Collect(S1 *p0)
{
    int r0 = BattleUnit_GetEffects(p0->f0, ((char*)p0 + 16), ((char*)p0 + 24), p0->f8, 0xC);
    p0->fC = r0;
    int r1 = BattleUnit_GetEffects(p0->f0, ((char*)p0 + 36), ((char*)p0 + 44), p0->f8, 0xD);
    p0->f20 = r1;
    int r2 = BattleUnit_GetEffects(p0->f0, ((char*)p0 + 56), ((char*)p0 + 64), p0->f8, 0xE);
    p0->f34 = r2;
    int r3 = BattleUnit_GetEffects(p0->f0, ((char*)p0 + 76), ((char*)p0 + 84), p0->f8, 0xF);
    p0->f48 = r3;
    int r4 = BattleUnit_GetEffects(p0->f0, ((char*)p0 + 96), ((char*)p0 + 104), p0->f8, 0x10);
    p0->f5C = r4;
    int r5 = BattleUnit_GetEffects(p0->f0, ((char*)p0 + 116), ((char*)p0 + 124), p0->f8, 0x11);
    p0->f70 = r5;
    int r6 = BattleUnit_GetEffects(p0->f0, ((char*)p0 + 136), ((char*)p0 + 144), p0->f8, 0x22);
    p0->f84 = r6;
    return r6;
}
