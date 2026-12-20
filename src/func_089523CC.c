#include "game/funcs.h"
#include "game/protos.h"
typedef struct V3 { float x, y, z; } V3;
typedef struct Trail { V3 p[16]; } Trail;
typedef struct Pool {
    Trail trail[105];
    char pad4EC0[0xA368 - 0x4EC0];
    V3 vel[105];
    char padA854[0xBB08 - 0xA854];
    unsigned char life[126];
    unsigned char r[126];
    unsigned char g[126];
    unsigned char b[126];
    unsigned char a[126];
} Pool;
typedef struct Fx { Pool *pool; signed char flags; char pad5[7]; unsigned char max; unsigned char cur; unsigned char step; char padF; unsigned char fade; unsigned char level; } Fx;
extern Fx D_08B6C970;
int func_08946A84(void);
void func_089523CC(void)
{
    int i;
    int n;
    int v;
    if (!(D_08B6C970.flags & 8)) {
        D_08B6C970.level = func_08946A84() & 0xFF;
    } else {
        n = 20 - D_08B6C970.step;
        if (n < 1)
            n = 1;
        v = D_08B6C970.level - D_08B6C970.level / n;
        if (v < 0)
            v = 0;
        D_08B6C970.level = v;
    }
    for (i = 0; i < 105; i++) {
        if (D_08B6C970.pool->a[i] < D_08B6C970.fade / 2) {
            D_08B6C970.pool->r[i] -= 0x10;
            if (D_08B6C970.pool->r[i] < 0x20)
                D_08B6C970.pool->r[i] = 0xFF;
            D_08B6C970.pool->g[i] -= 0x10;
            if (D_08B6C970.pool->g[i] < 0x20)
                D_08B6C970.pool->g[i] = 0xFF;
            D_08B6C970.pool->b[i] -= 0x10;
            if (D_08B6C970.pool->b[i] < 0x20)
                D_08B6C970.pool->b[i] = 0xFF;
        }
        if (D_08B6C970.pool->a[i] < D_08B6C970.step / 2 && D_08B6C970.cur < D_08B6C970.step) {
            v = D_08B6C970.pool->life[i] - D_08B6C970.pool->life[i] / (D_08B6C970.max - D_08B6C970.step);
            if (v < 0)
                v = 0;
            D_08B6C970.pool->life[i] = v;
            Vfpu_Vec3Add(&D_08B6C970.pool->vel[i], &D_08B6C970.pool->vel[i], &D_08B6C970.pool->vel[i]);
            Vfpu_Vec3Add(&D_08B6C970.pool->trail[i].p[1], &D_08B6C970.pool->trail[i].p[1], &D_08B6C970.pool->vel[i]);
        }
    }
}
