extern "C" int BattleUnit_CheckCond(int, int);
extern "C" int BattleUnit_PlayActionVoice(int, int);
extern "C" int BattleUnit_ActionVoiceIf(int p0, int mode, int p2)
{
    int result = BattleUnit_CheckCond(p0, p2);
    if (result == 0) {
        return 0;
    }
    BattleUnit_PlayActionVoice(p0, mode);
    return 0;
}
