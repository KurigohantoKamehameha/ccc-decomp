typedef struct Mat4 { float m[16]; } Mat4;
typedef struct Vec4 { float x, y, z, w; } Vec4;
typedef struct Node { int pad[4]; Mat4 world; Mat4 local; short flags; char pad3[0x108 - 0x92]; float pos[3]; float scale[3]; float rot[3]; } Node;
extern void Vfpu_Mat4Identity(Mat4 *);
extern void Vfpu_Mat4Mul(Mat4 *, Mat4 *, Mat4 *);
extern void func_089478A0(Mat4 *, Mat4 *, float);
extern void func_089478D8(Mat4 *, Mat4 *, float);
extern void func_08947910(Mat4 *, Mat4 *, float);
extern void func_08947140(Mat4 *, Mat4 *, float, float, float);
extern void func_08998CAC(Mat4 *, Mat4 *, Vec4 *);
void func_089541DC(Node *n)
{
    Mat4 rot, scale, m, unused;
    Vec4 v;
    if (n->flags & 0x20)
        return;
    if (n->flags & 0x40)
        return;
    if ((n->flags & 1) || (n->flags & 2) || (n->flags & 4)) {
        Vfpu_Mat4Identity(&rot);
        Vfpu_Mat4Identity(&scale);
        Vfpu_Mat4Identity(&m);
        Vfpu_Mat4Identity(&unused);
        func_089478A0(&rot, &rot, n->rot[0]);
        func_089478D8(&rot, &rot, n->rot[1]);
        func_08947910(&rot, &rot, n->rot[2]);
        func_08947140(&scale, &scale, n->scale[0], n->scale[1], n->scale[2]);
        Vfpu_Mat4Mul(&m, &rot, &scale);
        v.x = n->pos[0];
        v.y = n->pos[1];
        v.z = n->pos[2];
        v.w = 0.0f;
        func_08998CAC(&n->world, &m, &v);
        func_08998CAC(&n->local, &scale, &v);
    } else {
        Vfpu_Mat4Identity(&n->world);
        Vfpu_Mat4Identity(&n->local);
    }
}
