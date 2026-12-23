typedef struct {
    int f00;
    int f04;
    int f08;
    int f0C;
    void *f10;
    int f14;
    int f18;
    int f1C;
} SubA;
typedef struct {
    int f00;
    int f04;
    int f08;
    void *f0C;
} SubB;
typedef struct {
    int f00;
    int f04;
    SubA *f08;
    SubB *f0C;
} Res;
extern unsigned char g_UseEdramTextures;
extern char D_089BE460[1];
int Edram_GetFreeSize(void);
int TexBank_GetResourceSize(Res *);
void *Edram_New(int, const char *, int);
void *memset(void *, int, unsigned int);
void *memcpy(void *, const void *, unsigned int);
void TexBank_DeleteResource(Res *);
Res *TexBank_CreateResource(Res *a0) {
    int err = 0;
    Res *dst;
    int i;
    if (!g_UseEdramTextures) {
        return 0;
    }
    if (Edram_GetFreeSize() < TexBank_GetResourceSize(a0)) {
        return 0;
    }
    dst = (Res *)Edram_New(0x10, D_089BE460, 0x303);
    if (!dst) {
        return 0;
    }
    memset(dst, 0, 0x10);
    dst->f08 = (SubA *)Edram_New(a0->f00 * 0x20, D_089BE460, 0x309);
    if (!dst->f08) {
        TexBank_DeleteResource(dst);
        return 0;
    }
    memset(dst->f08, 0, a0->f00 * 0x20);
    dst->f00 = a0->f00;
    dst->f04 = a0->f04;
    if (dst->f08) {
        for (i = 0; i < a0->f00; i++) {
            memcpy(&dst->f08[i], &a0->f08[i], 0x20);
            dst->f08[i].f10 = Edram_New(a0->f08[i].f0C, D_089BE460, 0x31A);
            if (dst->f08[i].f10) { memcpy(dst->f08[i].f10, a0->f08[i].f10, a0->f08[i].f0C); } else { err = 1; break; }
        }
        if (!err) {
            if (a0->f04) {
                dst->f0C = (SubB *)Edram_New(a0->f04 * 0x10, D_089BE460, 0x326);
                if (dst->f0C) {
                    memset(dst->f0C, 0, a0->f04 * 0x10);
                    for (i = 0; i < a0->f04; i++) {
                        memcpy(&dst->f0C[i], &a0->f0C[i], 0x10);
                        dst->f0C[i].f0C = Edram_New(dst->f0C[i].f04, D_089BE460, 0x32D);
                        if (dst->f0C[i].f0C) { memcpy(dst->f0C[i].f0C, a0->f0C[i].f0C, dst->f0C[i].f04); } else { err = 1; break; }
                    }
                } else {
                    err = 1;
                }
            } else {
                dst->f0C = 0;
            }
        }
    }
    if (err == 1) {
        TexBank_DeleteResource(dst);
        dst = 0;
    }
    return dst;
}
