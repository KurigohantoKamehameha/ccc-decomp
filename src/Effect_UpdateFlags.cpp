typedef struct {
    char pad00[0x90];
    short flags;
    char pad92[0x76];
    float positionX;
    float positionY;
    float positionZ;
    float rotationX;
    float rotationY;
    float rotationZ;
    float scaleX;
    float scaleY;
    float scaleZ;
    float f12C;
    float colorR;
    float colorG;
    float colorB;
    float colorA;
} Obj;
extern "C" void Effect_UpdateFlags(Obj *a0) {
    if (!(a0->flags & 0x20)) {
        unsigned short v;
        v = ((-0.00001f < a0->positionX < 0.00001f) &&
             (-0.00001f < a0->positionY < 0.00001f) &&
             (-0.00001f < a0->positionZ < 0.00001f)) ? 0 : 1;
        v &= 1; a0->flags = (a0->flags & ~1) | v;
        v = ((-0.00001f < a0->rotationX < 0.00001f) &&
             (-0.00001f < a0->rotationY < 0.00001f) &&
             (-0.00001f < a0->rotationZ < 0.00001f)) ? 0 : 1;
        v &= 1; a0->flags = (a0->flags & ~2) | (v << 1);
        v = ((-0.00001f < a0->scaleX < 0.00001f) &&
             (-0.00001f < a0->scaleY < 0.00001f) &&
             (-0.00001f < a0->scaleZ < 0.00001f)) ? 0 : 1;
        v &= 1; a0->flags = (a0->flags & ~4) | (v << 2);
    }
    {
        unsigned short v = (a0->colorR == 1.0f && a0->colorG == 1.0f && a0->colorB == 1.0f && a0->colorA == 1.0f) ? 0 : 1;
        v &= 1; a0->flags = (a0->flags & ~0x10) | (v << 4);
    }
}
