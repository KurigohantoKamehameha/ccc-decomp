#include "game/funcs.h"
typedef struct {
    void *f00;
    void *f04;
} Pair;
typedef struct {
    int f00;
    int f04;
    int f08;
    int f0C;
} Entry10;
typedef struct {
    int f00;
    char pad04[0x14];
} Sub18;
typedef struct {
    int f00;
    int f04;
    Sub18 *f08;
} Obj08;
extern void *D_08A29770;
extern int D_08A29774;
extern int D_08A29778;
extern int D_08A2977C;
extern int D_08A29780;
extern Pair *D_08B69AD8;
extern Pair *D_08B69ADC;
extern int D_08B69BC0[0x400];
extern Entry10 D_08B6ABC0[0x80];
extern void *memset(void *, int, unsigned int);
extern void PrimFilter_InitBuffer(void);
extern Obj08 *func_088F05A0(int, int);
int func_088E7048(int a0, int a1, int a2) {
    int i;
    Obj08 *o;
    if (D_08A29770 != 0) {
        return 0;
    }
    D_08A29770 = Mem_NewArray(a0);
    memset(D_08A29770, 0, a0);
    D_08A29780 = a0;
    D_08A29774 = a1;
    D_08A29778 = a2;
    D_08A2977C = 0;
    D_08B69AD8 = (Pair *)Mem_NewArray(a1 * 8);
    for (i = 0; i < a1; i++) {
        D_08B69AD8[i].f00 = Mem_NewArray(a2 * 8);
        D_08B69AD8[i].f04 = Mem_NewArray(a2 * 4);
        memset(D_08B69AD8[i].f00, 0, a2 * 8);
        memset(D_08B69AD8[i].f04, 0, a2 * 4);
    }
    D_08B69ADC = (Pair *)Mem_NewArray(a1 * 8);
    for (i = 0; i < a1; i++) {
        D_08B69ADC[i].f00 = Mem_NewArray(a2 * 8);
        D_08B69ADC[i].f04 = Mem_NewArray(a2 * 4);
        memset(D_08B69ADC[i].f00, 0, a2 * 8);
        memset(D_08B69ADC[i].f04, 0, a2 * 4);
    }
    for (i = 0; i < 0x400; i++) {
        D_08B69BC0[i] = -1;
    }
    for (i = 0; i < 0x80; i++) {
        D_08B6ABC0[i].f00 = -1;
        D_08B6ABC0[i].f08 = 0;
    }
    PrimFilter_InitBuffer();
    o = func_088F05A0(1, 4);
    o->f08[0].f00 = 2;
    o->f08[1].f00 = 2;
    o->f08[2].f00 = 2;
    o->f08[3].f00 = 0x20;
    return 1;
}
