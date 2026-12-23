extern "C" {

typedef struct Atrac {
    char pad0[0xC];
    int fC;
    int f10;
    int f14;
} Atrac;
extern unsigned char D_08ADFB70[1];
extern unsigned char D_08ADFB72[1];
extern int D_08ADFB88[1];
int sceAtracReleaseAtracID(int);
void Atrac_CloseFile(Atrac *);
void Atrac_Close(Atrac *a) {
    if (a->f14 >= 0) {
        sceAtracReleaseAtracID(a->f14);
        a->f14 = -1;
    }
    if (a->f10 >= 0) {
        a->f10 = -1;
    }
    Atrac_CloseFile(a);
    D_08ADFB70[a->fC] = 0;
    D_08ADFB72[a->fC] = 0;
    D_08ADFB88[a->fC] = 0;
}

}
