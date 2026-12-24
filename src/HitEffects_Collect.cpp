struct Args;
struct S1 {
    int source;
    char pad4[0x4];
    int mode;
    int hpDrainCount;
    char pad10[0x10];
    int mpDrainCount;
    char pad24[0x10];
    int stunCount;
    char pad38[0x10];
    int effect15Count;
    char pad4C[0x10];
    int chargeCount;
    char pad60[0x10];
    int effect17Count;
    char pad74[0x10];
    int effect34Count;
};

extern "C" int BattleUnit_GetEffects(int, void *, void *, int, int);

extern "C" int HitEffects_Collect(Args *args)
{
    S1 *p0 = (S1 *)args;
    int r0 = BattleUnit_GetEffects(p0->source, ((char *)p0 + 16), ((char *)p0 + 24), p0->mode, 0xC);
    p0->hpDrainCount = r0;
    int r1 = BattleUnit_GetEffects(p0->source, ((char *)p0 + 36), ((char *)p0 + 44), p0->mode, 0xD);
    p0->mpDrainCount = r1;
    int r2 = BattleUnit_GetEffects(p0->source, ((char *)p0 + 56), ((char *)p0 + 64), p0->mode, 0xE);
    p0->stunCount = r2;
    int r3 = BattleUnit_GetEffects(p0->source, ((char *)p0 + 76), ((char *)p0 + 84), p0->mode, 0xF);
    p0->effect15Count = r3;
    int r4 = BattleUnit_GetEffects(p0->source, ((char *)p0 + 96), ((char *)p0 + 104), p0->mode, 0x10);
    p0->chargeCount = r4;
    int r5 = BattleUnit_GetEffects(p0->source, ((char *)p0 + 116), ((char *)p0 + 124), p0->mode, 0x11);
    p0->effect17Count = r5;
    int r6 = BattleUnit_GetEffects(p0->source, ((char *)p0 + 136), ((char *)p0 + 144), p0->mode, 0x22);
    p0->effect34Count = r6;
    return r6;
}
