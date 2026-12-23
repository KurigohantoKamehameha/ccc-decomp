extern "C" int Mob_GetPartPriority(int, int, int);
extern "C" int func_088BA344(int p0, int p1){ if (!(p1 >= 0)) { return -1; } int r0 = Mob_GetPartPriority(p0, p1, p1); return r0; }
