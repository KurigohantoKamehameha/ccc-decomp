struct __attribute__((aligned(16))) M { float m[16]; };
struct V3 { union { struct { float x, y, z; }; float v[3]; }; };
struct O { char p[0x6C]; V3 rot; char q[0xAC - 0x78]; int order; };
extern "C" { extern M D_08AEFE80; void Vfpu_Mat4Identity(M *); void sceVfpuMatrix4RotX(M *, float, M *); void sceVfpuMatrix4RotY(M *, float, M *); void sceVfpuMatrix4RotZ(M *, float, M *);
void func_08947210(M *, M *, float, float, float); void func_08947328(M *, M *, float, float, float); void func_08947440(M *, M *, float, float, float); void func_08947558(M *, M *, float, float, float); void func_08947670(M *, M *, float, float, float); void func_08947788(M *, M *, float, float, float); }
extern "C" M *func_08941040(O *o, V3 *r)
{
    Vfpu_Mat4Identity(&D_08AEFE80);
    if (!((-0.00001f < r->v[0] < 0.00001f) && (-0.00001f < r->v[1] < 0.00001f) && (-0.00001f < r->v[2] < 0.00001f))) {
        if (r->x != 0.0f && r->y == 0.0f && r->z == 0.0f) { sceVfpuMatrix4RotX(&D_08AEFE80, r->x, &D_08AEFE80); return &D_08AEFE80; }
        if (r->x == 0.0f && r->y != 0.0f && r->z == 0.0f) { sceVfpuMatrix4RotY(&D_08AEFE80, r->y, &D_08AEFE80); return &D_08AEFE80; }
        if (r->x == 0.0f && r->y == 0.0f && r->z != 0.0f) { sceVfpuMatrix4RotZ(&D_08AEFE80, r->z, &D_08AEFE80); return &D_08AEFE80; }
        float z, y, x; x = o->rot.x; y = o->rot.y; z = o->rot.z;
        switch (o->order) {
        case 0: { M t; func_08947210(&t, &D_08AEFE80, x, y, z); break; }
        case 1: { M t; func_08947328(&t, &D_08AEFE80, x, y, z); break; }
        case 2: { M t; func_08947440(&t, &D_08AEFE80, x, y, z); break; }
        case 3: { M t; func_08947558(&t, &D_08AEFE80, x, y, z); break; }
        case 4: { M t; func_08947670(&t, &D_08AEFE80, x, y, z); break; }
        case 5: { M t; func_08947788(&t, &D_08AEFE80, x, y, z); break; }
        }
    }
    return &D_08AEFE80;
}
