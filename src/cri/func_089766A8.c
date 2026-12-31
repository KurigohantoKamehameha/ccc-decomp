#include "game/ref.h"
#include "game/addr.h"

typedef struct { int f0; REF(void) f4; REF(void) f8; int fC, f10, f14, f18, f1C, f20, f24; } Cfg;

extern void *memset(void *, int, UAddr);
extern void func_08976B34(void);
extern int func_089845E4(void *, int, const char *, const char *, int);
extern int func_08976F28(void *, Cfg *);
extern int func_08976AB0(void *, int);
extern int func_08976ADC(void *, int);
extern int func_08976B08(void *, int);
extern int func_08977268(Addr, int);
extern int func_089848EC(int, const char *);

extern char D_08AF1168[1][0xFC], D_08AF12FC[1][0x12C], D_08AF1264[1][0x98], D_08AF1148[1][0x20];

typedef struct { char c; } S1; extern char D_08AF1428[1], D_08AF142C[1];
 extern int D_08AF1134, D_08AF1138[1], D_08AF113C[1], D_08AF1140[1], D_08AF1144[1];

extern const char D_08A22A1C[], D_08A22A38[], D_08A22A40[];

int func_089766A8(int a)
{
    int i, n; char *p, *q;
    func_08976B34();
    D_08AF1134 = 1;
    memset(D_08AF1168, 0, sizeof(D_08AF1168));
    memset(D_08AF12FC, 0, sizeof(D_08AF12FC));
    p = D_08AF1428; q = D_08AF142C; *p = 0; *q = 0;
    for (i = 0; i < 1; i++) {
        Cfg c = { 0 }; c.f0 = a;
        func_089845E4(D_08AF1148[i], 0x20, D_08A22A38, D_08A22A1C, i);
        c.f4 = D_08AF1148[i]; c.f8 = D_08AF1264[i]; c.fC = 0x98; c.f10 = 0x1000; c.f14 = 0x32;
        D_08AF1138[i] = func_08976F28(D_08AF1168[i], &c);
        if (D_08AF1138[i] == 0) { func_089848EC(0, D_08A22A40); return -1; }
        D_08AF113C[i] = func_08976AB0(D_08AF12FC[i], 0x12C);
        D_08AF1140[i] = func_08976ADC((void *)(i * 1 + (Addr)p), 1);
        D_08AF1144[i] = func_08976B08((void *)(i + (UAddr)q), 1);
        n = D_08AF1138[i]; func_08977268(n, 0x32);
    }
    return 0;
}

