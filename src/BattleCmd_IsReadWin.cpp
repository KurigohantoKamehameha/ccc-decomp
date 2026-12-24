extern "C" int BattleCmd_IsReadWin(int p0){  return ((((unsigned int)(p0 ^ 0x7) < 1) | ((unsigned int)(p0 ^ 0x8) < 1)) | ((unsigned int)(p0 ^ 0x9) < 1)); }
