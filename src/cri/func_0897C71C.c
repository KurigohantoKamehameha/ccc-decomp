typedef struct { int f0, f4, f8, fC, f10, f14, f18, f1C, f20; char pad24[0xC]; long long f30; char pad38[8]; long long f40; int f48; char pad4C[8]; int f54, f58, f5C, f60; signed char f64, f65, f66, f67, f68, f69, f6A, f6B; } S;
extern const char D_08A23ECC[1], D_08A23F1C[1], D_08A23F50[1]; extern int func_089848EC(int, const char *);
int func_0897C71C(S *s, int a1, int a2, int a3, int a4, int a5, int a6, int a7, int b0, int b1, long long b2, int b4, int b5, int b6, long long b7)
{
    int v;
    if (s->fC != 0 && s->fC != 6 && s->fC != 7) { func_089848EC(0, D_08A23ECC); return -1; }
    if (b6 < b4) { func_089848EC(0, D_08A23F1C); return -1; }
    if (b2 < 0) { func_089848EC(0, D_08A23F50); return -1; }
    s->f0 = a1; s->f20 = b0; s->f4 = a2; s->f65 = b1; s->f66 = a3; s->f68 = a4; s->f1C = a5; s->f6B = 0;
    if (a6 != 0) { s->f69 = a6; s->f6A = 0; } else { s->f69 = 0; s->f6A = 0; } s->f8 = a7; s->f40 = b2; s->f60 = b5; s->f48 = b4; s->f30 = b7; s->f5C = b6; s->f67 = 0; s->f54 = 0; s->f58 = 0; s->f10 = 0; s->f14 = 0; s->f64 = 0; s->f18 = 0;
    if (b4 > 0) { if (b6 > 0) { v = 1; goto set; } } if (s->f4 != 0) { if (s->f66 == 0) v = 6; else v = 1; } else { if (s->f66 == 0) v = 1; else v = 6; } set: s->fC = v;
    return 0;
}
