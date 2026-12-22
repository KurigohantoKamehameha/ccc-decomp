#ifdef __cplusplus
extern "C" {
#endif
typedef struct Flags { unsigned int b0 : 1, b1 : 1, b2 : 1, b3 : 1, rest : 28; } Flags;
typedef struct Hdr { unsigned short off; } Hdr;
extern Flags D_08AF0CE0;
int func_08953B6C(int *, void *, void *);
int func_08955E1C(void *, void *, int, int);
int func_08956770(void *p, int z) {
    int n; union { Hdr *h; char *c; } u;
    if ((D_08AF0CE0.b2 || D_08AF0CE0.b3) && p) {
        if (func_08953B6C(&n, &u, p)) {
            if (u.h->off) return func_08955E1C(u.h, u.c + u.h->off, n, z);
        }
    }
    return 0;
}
#ifdef __cplusplus
}
#endif
