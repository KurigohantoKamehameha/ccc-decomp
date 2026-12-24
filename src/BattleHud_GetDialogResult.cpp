struct S1 { char pad0[0x6E0]; int f6E0; int f6E4; };
extern "C" int BattleHud_GetDialogResult(S1 *p0)
{
    if (!(p0->f6E0 != 0)) {
        if (!(p0->f6E4 == 0)) {
            if (!(p0->f6E4 != 1)) {
                return -1;
            }
            return 0;
        }
        return 1;
    }
    return 0;
}
