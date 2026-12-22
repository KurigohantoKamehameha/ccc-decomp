#include "game/types.h"

#define SINE_THRESHOLD_BITS 0x3851B717
#define VFPU_SQRT_HALF 3

extern "C" void func_089076B0(Vec4 *out, const Vec4 *start, const Vec4 *end, float weight)
{
    Vec4 saved;
    Vec4 *scratch = &saved;
    _asm {
        .set noreorder
        mfc1 $8, weight
        mtv $8, S031
        lv.q C010, 0(start)
        lv.q C020, 0(end)
        vcst.s S001, VFPU_SQRT_HALF
        vpfxd 1,m,m,m
        vdot.q S000, C010, C020
        vfim.s S002, 0.998046875
        vcmp.s ge, S000, S002
        bvt 0, blend
        vocp.s S030, S031
        vcmp.s lt, S000[|x|], S001
        vasin.s S032, S000[|x|]
        bvtl 0, angleReady
        vocp.s S032, S032
        vmul.s S001, S000, S000
        vpfxd 0,m,m,m
        vocp.s S001, S001
        vsqrt.s S001, S001
        vasin.s S032, S001
    angleReady:
        vzero.s S001
        .set noat
        li $1, SINE_THRESHOLD_BITS
        mtv $1, S002
        .set at
        vscl.p C030, C030, S032
        vcmp.s lt, S000, S001
        sv.q C000, 0(scratch)
        vmov.q C000, C030
        vsin.t C030, C030
        vmov.q C030, C000
        lv.q C000, 0(scratch)
        vcmovt.q C020, C020[-x,-y,-z,-w], 0
        vcmp.s lt, S032, S002
        vrcp.s S032, S032
        vscl.p C030, C030, S032
        bvtl 0, storeResult
        vmov.q C000, C010
    blend:
        vscl.q C000, C010, S030
        vscl.q C030, C020, S031
        vadd.q C000, C000, C030
    storeResult:
        sv.q C000, 0(out)
    }
}
