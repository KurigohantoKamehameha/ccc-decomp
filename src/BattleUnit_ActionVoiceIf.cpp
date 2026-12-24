struct BattleUnit;
extern "C" int BattleUnit_CheckCond(int, int);
extern "C" int BattleUnit_PlayActionVoice(int, int);

extern "C" int BattleUnit_ActionVoiceIf(BattleUnit *unit, int mode, int p2)
{
    int result = BattleUnit_CheckCond((int)unit, p2);
    if (result == 0) {
        return 0;
    }
    BattleUnit_PlayActionVoice((int)unit, mode);
    return 0;
}
