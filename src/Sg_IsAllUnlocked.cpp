extern "C" int Sg_CountUnlocked();
extern "C" int Sg_IsAllUnlocked(void){ int r0 = Sg_CountUnlocked(); return ((unsigned int)(r0 ^ 0x9) < 1); }
