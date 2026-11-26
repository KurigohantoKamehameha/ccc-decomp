/* 0x08979D40 — matches GCC 3.3.3 PSP build (tools/gcc33) -O2 -G0 -mabi=eabi -mlong32 -mgp32 -mno-abicalls -mips2 -mgas -msplit-addresses -mtune=r4000 -msingle-float. */
extern char D_08A2360C[1], D_08A23628[1], D_08A23640[1], D_08A23648[1], D_08A2367C[1], D_08A236B0[1]; extern volatile int D_08A2B7E0, D_08A2B7DC; void func_089848EC(int, const char*); int sceIoDevctl(const char*, unsigned, void*, int, void*, int); int sceKernelCreateCallback(const char*, int (*)(int, int, void*), void*);
int func_0897A024(int, int, void*); int func_0897A044(int, int, void*);
void crifsioutil_RegisterCallbacks(void){
 if (D_08A2B7DC <= 0) { D_08A2B7DC = sceKernelCreateCallback(D_08A2360C, func_0897A024, 0); if (D_08A2B7DC <= 0) func_089848EC(0, D_08A236B0); }
 if (D_08A2B7E0 <= 0) { D_08A2B7E0 = sceKernelCreateCallback(D_08A23628, func_0897A044, 0); if (D_08A2B7E0 <= 0) func_089848EC(0, D_08A2367C); }
 if (D_08A2B7E0 > 0) { int h = D_08A2B7E0; if (sceIoDevctl(D_08A23640, 0x2415821, &h, 4, 0, 0) != 0) func_089848EC(0, D_08A23648); } }
