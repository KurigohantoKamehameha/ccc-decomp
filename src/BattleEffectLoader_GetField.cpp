struct S1 { char pad0[0x390]; int f390[1]; };
extern "C" int BattleEffectLoader_GetField(S1 *p0, int p1)
{
    if (p1 < 0) {
        return 0;
    }
    if ((p1 < 3) == 0) {
        return 0;
    }
    return p0->f390[p1];
}
