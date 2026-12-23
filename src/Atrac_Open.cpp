typedef struct A {
    int f0;
    void *f4;
    int f8;
    int fC;
    int f10;
    int f14;
    char p18[4];
    unsigned char f1C;
    char p1D[0x28 - 0x1D];
    int f28[2];
    int f30;
    int f34;
    int f38;
    int f3C;
} A;
extern "C" void *D_08A29A70[];
extern "C" int D_08ADFB88[];
extern "C" int MemFile_Read(int, int, void *, unsigned int, unsigned int);
extern "C" int func_0897AA14(int *);
extern "C" int File_ReadAsync(int, int, void *, int, unsigned int, int);
extern "C" int sceAtracSetDataAndGetID(void *, int);
extern "C" int sceAtracGetLoopStatus(int, int *, unsigned int *);
extern "C" int sceAtracSetLoopNum(int, int);
extern "C" int Atrac_Rewind(A *, int *, int, int);
extern "C" void Atrac_Close(A *);
extern "C" int Atrac_Open(A *a)
{
    int ok, n;
    a->f4 = D_08A29A70[a->fC];
    a->f8 = 0x20000;
    ok = 1;
    if (a->f38) {
        n = MemFile_Read(a->f38, a->f3C, a->f4, 0, a->f8);
    } else {
        if (func_0897AA14(&a->f34)) ok = 0;
        n = File_ReadAsync(a->f34, a->f0, a->f4, 0, a->f8, 1);
    }
    a->f14 = -1;
    if (ok) {
        a->f14 = sceAtracSetDataAndGetID(a->f4, n);
        if (a->f14 < 0) ok = 0;
        else Atrac_Rewind(a, &a->f10, a->f14, a->f28[a->f30]);
    }
    if (ok && a->f1C) {
        int st = 0;
        unsigned int lp = 0;
        sceAtracGetLoopStatus(a->f14, &st, &lp);
        int num = 0; if (a->f1C == 1) num = -1; sceAtracSetLoopNum(a->f14, num);
    }
    if (!ok) {
        Atrac_Close(a);
        return -1;
    }
    D_08ADFB88[a->fC] = 2;
    return 0;
}
