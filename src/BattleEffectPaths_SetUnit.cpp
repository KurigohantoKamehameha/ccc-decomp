struct BattleEffectPaths;
extern "C" char s_pak[];
extern "C" int BattleEffectPath_Set(int, int, void *, int);

extern "C" void BattleEffectPaths_SetUnit(BattleEffectPaths *battleEffectPaths, int p1, int p2)
{
    int p0 = (int)battleEffectPaths;
    if (p2 < 0) {
        return;
    }
    if ((p2 < 4) == 0) {
        return;
    }
    BattleEffectPath_Set(((p0 + (p2 << 7)) + 256), p1, (&s_pak), (p2 < 4));
}
