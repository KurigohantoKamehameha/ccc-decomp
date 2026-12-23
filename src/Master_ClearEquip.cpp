extern "C" int Master_SetEquip(int, int, int, int, int);
extern "C" int Master_ClearEquip(int p0, int p1, int p2){ int r0 = Master_SetEquip(p0, p1, -1, -1, (p2 & 0xFF)); return r0; }
