extern "C" int Chara_GetMaxHp(int);
extern "C" void func_08826DDC(int, int);
extern "C" int func_0882626C(void *t, int a, int b){ int r = (int)((float)(Chara_GetMaxHp(a) * b) / 100.0f); if (r > 0) func_08826DDC(a, r); return r; }
