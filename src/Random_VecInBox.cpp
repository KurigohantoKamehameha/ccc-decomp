extern "C" int Random_VecHalf(int);
extern "C" int func_08998824(int, int, int);
extern "C" int Random_VecInBox(int p0, int p1){ Random_VecHalf(p0); int r1 = func_08998824(p0, p0, p1); return r1; }
