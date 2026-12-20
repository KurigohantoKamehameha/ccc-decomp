extern "C" char D_089BE758[];
extern "C" int func_0890E4F0(int, int, void*);
extern "C" int sceKernelCreateCallback(const char*, int (*)(int, int, void*), void*);
extern "C" int scePowerRegisterCallback(int, int);
extern "C" int D_08A29A18;
extern "C" int D_08A29A1C;
extern "C" void* D_08A29A24;
extern "C" int Power_RegisterCallback(void){ D_08A29A18 = sceKernelCreateCallback(D_089BE758, func_0890E4F0, 0); if (D_08A29A18 <= 0) return 0; D_08A29A1C = scePowerRegisterCallback(-1, D_08A29A18); if (D_08A29A1C < 0) return 0; D_08A29A24 = 0; return 1; }
