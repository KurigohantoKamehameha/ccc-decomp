extern "C" char D_08AF08FC[];
extern "C" int D_08B6C970;
extern "C" int sceVfpuMemset(void*, int, int);
extern "C" int EffectHeap_New(int);
extern "C" int EffectScreen_Init(void){ sceVfpuMemset((&D_08AF08FC), 0, 0x3A0); D_08B6C970 = 0; int r1 = EffectHeap_New(0xBE80); D_08B6C970 = r1; return r1; }
