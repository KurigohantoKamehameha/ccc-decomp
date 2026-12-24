extern "C" int BattleCmd_IsReadWinOrLose(int p0){  return ((((unsigned int)(p0 ^ 0x4) < 1) | ((unsigned int)(p0 ^ 0x5) < 1)) | ((unsigned int)(p0 ^ 0x6) < 1)); }
