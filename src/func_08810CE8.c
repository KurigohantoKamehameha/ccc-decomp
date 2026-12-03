typedef struct Vec3 { float x, y, z; } Vec3;
typedef struct Mat { float m[4][4]; } Mat;

typedef struct V4 { float x, y, z; int w; } V4;
typedef struct O { char pad[0x200]; V4 v; char pad210[0x10]; int f220; char pad224[0x1D]; unsigned char f241; } O;
void func_08810CE8(O *o, V4 *v)
{
    o->v = *v;
    o->f220 = 1;
    o->f241 = 1;
}
