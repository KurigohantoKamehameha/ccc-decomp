extern "C" int Chara_GetLevel(int);
extern "C" int Actor_CompareLevel(int p0, int p1){ int ret; int r0 = Chara_GetLevel(p1); int r1 = Chara_GetLevel(p0); if (((r0 - r1) < 4) == 0) { ret = 0x0; } else { if (((r0 - r1) < -1) != 0) { ret = 0x2; } else { ret = 0x1; } } return ret; }
