extern "C" {
struct V4 { float x, y, z; int w; V4() {} V4(float a, float b, float c) { x = a; y = b; z = c; } };
struct Obj { char pad[0x20]; char sub[0x68]; int f88; int f8C; float f90; float f94; char pad2[0xC]; int fA4; char pad3[8]; V4 dir; V4 pos; int col; char pad4[0xC]; int fE0; float fE4; float fE8; int pad5; int fF0; int fF4; };
void CollisionGroup_Init(void *);
void BgField_ResetState(Obj *o)
{
    o->fA4 = 1;
    o->dir = V4(0.0f, 0.93969297f, 0.34202f);
    o->pos = V4(0.0f, 0.0f, 0.0f);
    o->col = 0x80FFFFFF;
    o->f88 = 0;
    o->f90 = 0.0f;
    o->f94 = 1000.0f;
    o->f8C = 0;
    o->fE0 = 0;
    o->fE4 = 0.0f;
    o->fF0 = 0;
    o->fE8 = 0.0f;
    o->fF4 = 0;
    CollisionGroup_Init(o->sub);
}

}
