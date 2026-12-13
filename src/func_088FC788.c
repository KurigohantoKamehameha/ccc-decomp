typedef struct Vec4 { float x, y, z, w; } Vec4;
typedef struct Vec3 { float x, y, z; } Vec3;
typedef struct Box { char pad[0x20]; Vec3 lo; Vec3 hi; } Box;
typedef struct Obj { int f0; Box *box; char pad[0x30 - 8]; float scale; } Obj;
void func_088FC788(Obj *o, Vec4 *hi, Vec4 *lo)
{
    Vec4 b, a;
    a.x = o->box->lo.x * o->scale;
    a.y = o->box->lo.y * o->scale;
    a.z = o->box->lo.z * o->scale;
    b.x = o->box->hi.x * o->scale;
    b.y = o->box->hi.y * o->scale;
    b.z = o->box->hi.z * o->scale;
    if (hi) { hi->x = b.x; hi->y = b.y; hi->z = b.z; }
    if (lo) { lo->x = a.x; lo->y = a.y; lo->z = a.z; }
}
