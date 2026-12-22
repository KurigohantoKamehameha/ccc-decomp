struct __attribute__((aligned(16))) V { float x, y, z; int w; V() {} V(const V &o) : x(o.x), y(o.y), z(o.z) {} };
extern "C" void Vfpu_Vec3Scale(V *, const V *, float);
inline void Copy(V &o, const V &r) { o.x = r.x; o.y = r.y; o.z = r.z; }
struct V4 { float x, y, z, w; } __attribute__((aligned(16)));
struct Mat { V4 r[4]; };
extern "C" { void Vfpu_Mat4Identity(Mat *); void sceVfpuMatrix4RotY(Mat *, Mat *, float); void func_08998CAC(Mat *, Mat *, V4 *); void *memcpy(void *, const void *, unsigned); float sceVfpuScalarAtan2(float, float); }
struct Chr { char p[0x14]; float width; };
struct Actor { char p00[0x1C]; int flags; char p20[0x1C]; int f3C, f40; char p44[0x19C]; Mat world; char p220[0x728]; Chr *chr; char p94C[0x10]; int f95C, f960; char p964[0xC]; V f970; char p980[0xA0]; V pos; char pA30[0x10]; V prev; };
struct Obj { char p00[0xEC]; int fEC; char pF0[0xEC]; void *f1DC, *f1E0; };
struct Node { Obj *data; Node *next; };
struct List { Node head; Node *Begin() { return head.next; } Node *End() { return &head; } };
struct Lists { char p[0x230]; List head; };
extern "C" {
extern Lists *g_FieldObjLists[4];
int Field_HasFlag(int);
int func_088F6ABC(void *, V *, V *, int, int, V4 *, V *, int *, int);
int func_088F6320(void *, V *, V *, int, V4 *, V *, int);
int func_088F6830(void *, V *, int, int, V4 *, V *, int *, float);
}
inline void Set(V &v, float x, float y, float z) { v.x = x; v.y = y; v.z = z; }
inline void operator*=(V &a, float k) { V n; V *p = &n; V r; Vfpu_Vec3Scale(&r, &a, k); Copy(n, r); a = n; }
extern "C" void func_088DF6C4(Actor *a)
{
    if (Field_HasFlag(0x10000000))
        return;
    if (a->flags & 0x100)
        return;
    for (int k = 0; k < 4; k++) {
        for (Node *nd = g_FieldObjLists[k]->head.Begin(); nd != g_FieldObjLists[k]->head.End(); nd = nd->next) {
            Obj *o = nd->data;
            if (!o)
                continue;
            if (o->fEC & 0x10008)
                continue;
            if (!o->f1DC)
                continue;
            if (!o->f1E0)
                continue;
            V from, to, n;
            V4 hit;
            int count;
            float yaw = sceVfpuScalarAtan2(a->world.r[2].x, a->world.r[2].z);
            from.x = a->world.r[3].x;
            from.y = a->world.r[3].y + 100.0f;
            from.z = a->world.r[3].z;
            Set(to, a->world.r[3].x, a->world.r[3].y - 100.0f, a->world.r[3].z);
            a->f40 &= ~0x100;
            int moved = 0;
            if ((a->f3C & 0x40) || (a->f40 & 0x1000000)) {
                from.x = a->world.r[3].x;
                from.y = a->prev.y;
                from.z = a->world.r[3].z;
                to = a->prev;
                from.y += 0.5f;
                to.y += 0.5f;
                if (func_088F6320(o->f1E0, &from, &to, 2, &hit, &n, 0)) {
                    a->world.r[3].x = hit.x + n.x * a->chr->width;
                    a->world.r[3].z = hit.z + n.z * a->chr->width;
                    from.x = a->world.r[3].x;
                    from.y = a->world.r[3].y + 100.0f;
                    from.z = a->world.r[3].z;
                    Set(to, a->world.r[3].x, a->world.r[3].y - 100.0f, a->world.r[3].z);
                    a->f960 = func_088F6ABC(o->f1DC, &from, &to, 1, 1, &hit, &a->f970, &a->f95C, 0);
                    if (a->f960)
                        a->world.r[3].y = hit.y;
                }
            }
            from.x = a->world.r[3].x;
            from.y = a->world.r[3].y + 0.6f;
            from.z = a->world.r[3].z;
            for (int i = 0; i < 2; i++) {
                count = 0;
                hit.w = -99999.9f;
                if (func_088F6830(o->f1E0, &from, 2, 1, &hit, &n, &count, a->chr->width)) {
                    n *= hit.w;
                    from.x += n.x;
                    from.z += n.z;
                    moved = 1;
                    a->f40 |= 0x100;
                }
                if (count < 2)
                    break;
            }
            if (moved) {
                V4 q;
                q.x = from.x;
                q.y = a->world.r[3].y;
                q.z = from.z;
                q.w = 1.0f;
                Mat m;
                Vfpu_Mat4Identity(&m);
                sceVfpuMatrix4RotY(&m, &m, yaw);
                func_08998CAC(&m, &m, &q);
                memcpy(&a->world, &m, 0x40);
                a->pos.x = a->world.r[3].x;
                a->pos.y = a->world.r[3].y;
                a->pos.z = a->world.r[3].z;
            }
        }
    }
}
