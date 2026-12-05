extern "C" char D_08AF08FC[];
extern "C" int D_08B6C970;
extern "C" int sceVfpuMemset(void*, int, int);
extern "C" int func_089479AC(int);
extern "C" int func_0894E1C8(void){ sceVfpuMemset((&D_08AF08FC), 0, 0x3A0); D_08B6C970 = 0; int r1 = func_089479AC(0xBE80); D_08B6C970 = r1; return r1; }
