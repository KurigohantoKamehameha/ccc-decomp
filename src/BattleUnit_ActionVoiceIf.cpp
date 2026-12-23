extern "C" int BattleUnit_CheckCond(int, int);
extern "C" int BattleUnit_PlayActionVoice(int, int);
extern "C" int BattleUnit_ActionVoiceIf(int p0, int p1, int p2){ int r0 = BattleUnit_CheckCond(p0, p2); if (r0 == 0) { return 0; } BattleUnit_PlayActionVoice(p0, p1); return 0; }
