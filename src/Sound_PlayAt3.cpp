typedef struct A {
    int f0;
    char p4[0xC - 4];
    int fC;
    char p10[0x38 - 0x10];
    int f38;
    int f3C;
} A;
extern "C" unsigned char D_08ADFB70[];
extern "C" unsigned char D_08ADFB72[];
extern "C" int D_08ADFB7C[];
extern "C" int D_08ADFB88[];
extern "C" int D_08A29A80[];
extern "C" char D_089BE864[];
extern "C" int At3_IsValidChannel(int);
extern "C" int ObjFile_FindDataByName(int, int, int *);
extern "C" int Atrac_Decode(unsigned int, void *);
extern "C" int sceKernelCreateThread(const char *, int (*)(unsigned int, void *), int, int, unsigned int, void *);
extern "C" int sceKernelStartThread(int, unsigned int, void *);
extern "C" int Sound_PlayAt3(A *a)
{
    if (!At3_IsValidChannel(a->fC)) return -1;
    if (D_08ADFB70[a->fC] == 1 || D_08ADFB72[a->fC] == 1) return -1;
    if (!a->f0) return -1;
    D_08ADFB70[a->fC] = 1;
    D_08ADFB72[a->fC] = 0;
    D_08ADFB7C[a->fC] = 0;
    a->f38 = ObjFile_FindDataByName(a->f0, 0, &a->f3C);
    D_08A29A80[a->fC] = sceKernelCreateThread(D_089BE864, Atrac_Decode, 0x10, 0x10000, 0, 0);
    if (D_08A29A80[a->fC] < 0) return -1;
    if (sceKernelStartThread(D_08A29A80[a->fC], 0x40, a)) {
        D_08ADFB70[a->fC] = 0;
        return -1;
    }
    D_08ADFB88[a->fC] = 1;
    return D_08A29A80[a->fC];
}
