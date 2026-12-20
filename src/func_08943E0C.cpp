#include "game/funcs.h"
#include "game/protos.h"
typedef struct V3 { float x, y, z; } V3;
typedef struct V4 { float x, y, z, w; } V4;
typedef struct __attribute__((aligned(16))) M4 { V4 r[4]; } M4;
typedef struct View { M4 view; M4 rot; char pad80[0x190 - 0x80]; float dist; float depth; V3 corner[4]; } View;
extern "C" View D_08B6C790;
extern "C" float func_08998954(V3 *, V3 *);
extern "C" bool func_08943E0C(float x, float y, float z, float r)
{
    V3 p;
    V3 n;
    float d;
    p.x = x;
    p.y = y;
    p.z = z;
    d = r - z;
    if (d < D_08B6C790.dist)
        return true;
    if (!(d <= D_08B6C790.depth))
        return true;
    n = D_08B6C790.corner[0];
    Vfpu_Vec3Normalize(&n, &n);
    if (func_08998954(&n, &p) < -r)
        return true;
    n = D_08B6C790.corner[1];
    Vfpu_Vec3Normalize(&n, &n);
    if (func_08998954(&n, &p) < -r)
        return true;
    n = D_08B6C790.corner[2];
    Vfpu_Vec3Normalize(&n, &n);
    if (func_08998954(&n, &p) < -r)
        return true;
    n = D_08B6C790.corner[3];
    Vfpu_Vec3Normalize(&n, &n);
    if (func_08998954(&n, &p) < -r)
        return true;
    return false;
}
