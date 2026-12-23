typedef struct {
    char pad00[0x90];
    short f90;
    char pad92[0x76];
    float f108;
    float f10C;
    float f110;
    float f114;
    float f118;
    float f11C;
    float f120;
    float f124;
    float f128;
    float f12C;
    float f130;
    float f134;
    float f138;
    float f13C;
} Obj;
extern "C" void Effect_UpdateFlags(Obj *a0) {
    if (!(a0->f90 & 0x20)) {
        unsigned short v;
        v = ((-0.00001f < a0->f108 < 0.00001f) &&
             (-0.00001f < a0->f10C < 0.00001f) &&
             (-0.00001f < a0->f110 < 0.00001f)) ? 0 : 1;
        v &= 1; a0->f90 = (a0->f90 & ~1) | v;
        v = ((-0.00001f < a0->f114 < 0.00001f) &&
             (-0.00001f < a0->f118 < 0.00001f) &&
             (-0.00001f < a0->f11C < 0.00001f)) ? 0 : 1;
        v &= 1; a0->f90 = (a0->f90 & ~2) | (v << 1);
        v = ((-0.00001f < a0->f120 < 0.00001f) &&
             (-0.00001f < a0->f124 < 0.00001f) &&
             (-0.00001f < a0->f128 < 0.00001f)) ? 0 : 1;
        v &= 1; a0->f90 = (a0->f90 & ~4) | (v << 2);
    }
    {
        unsigned short v = (a0->f130 == 1.0f && a0->f134 == 1.0f && a0->f138 == 1.0f && a0->f13C == 1.0f) ? 0 : 1;
        v &= 1; a0->f90 = (a0->f90 & ~0x10) | (v << 4);
    }
}
