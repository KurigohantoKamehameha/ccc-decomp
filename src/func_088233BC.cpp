struct __attribute__((aligned(16))) V { float x, y, z; int w; V() {} V(const V &o) : x(o.x), y(o.y), z(o.z) {} };
extern "C" {
void Vfpu_Vec3Sub(V *, const V *, const V *);
void Vfpu_Vec3Add(V *, const V *, const V *);
void Vfpu_Vec3Scale(V *, const V *, float);
}
inline void Copy(V &o, const V &r) { o.x = r.x; o.y = r.y; o.z = r.z; }
inline void Add(V &o, const V &a, const V &b) { V r; Vfpu_Vec3Add(&r, &a, &b); Copy(o, r); }
inline V operator-(const V &a, const V &b) { V o; V r; Vfpu_Vec3Sub(&r, &a, &b); Copy(o, r); return o; }
inline V operator+(const V &a, const V &b) { V o; V r; Vfpu_Vec3Add(&r, &a, &b); Copy(o, r); return o; }
inline V operator*(const V &a, float k) { V o; V r; const V *q = &a; Vfpu_Vec3Scale(&r, q, k); Copy(o, r); return o; }
inline void operator+=(V &a, const V &b) { V n; V *p = &n; Add(n, a, b); a = n; }
struct V4 { float x, y, z, w; } __attribute__((aligned(16)));
struct Mat { V4 r[4]; };
extern "C" { void Vfpu_Mat4Identity(Mat *); void sceVfpuMatrix4RotX(Mat *, Mat *, float); void sceVfpuMatrix4RotY(Mat *, Mat *, float); void func_08998CAC(Mat *, Mat *, V4 *); void func_08998BD4(V4 *, Mat *, V4 *); void *memcpy(void *, const void *, unsigned); double fabs(double); float sceVfpuScalarAtan2(float, float); }
inline float WL(float a) { if (a < -3.1415927f) a += 6.2831855f; return a; }
inline float Wrap(float a) { if (a > 3.1415927f) a -= 6.2831855f; else a = WL(a); return a; }
struct Cam { char p00[0x48]; int f48; char p4C[4]; char f50[0x2D0]; int f320, f324; char p328[0xB0]; int f3D8; };
struct Actor { char p00[0xC]; int kind; char p10[0x30]; int f40; char p44[0xC]; float speed; char p54[4]; float accel; char p5C[4]; float limit; char p64[0xA0]; int f104; char p108[0xD8]; Mat world; char p220[0x20]; int pad; char p244[0x10]; float sx, sy; char p25C[0x1980]; float rate;
    bool Moving() const { return sx != 0.0f || sy != 0.0f || (pad & 2) || (pad & 1) || (pad & 4) || (pad & 8); } };
extern "C" {
extern Cam *D_08A27468; extern int D_08A28358; extern float D_08A2835C;
float func_088F2E00(void *); float func_08822E94(Actor *, int *); float func_08988F74(float); float func_08988E4C(float); void Actor_SetRotationVec(Actor *, V *);
}
extern "C" void func_088233BC(Actor *a)
{
    int moved = 0;
    int flags = a->f40;
    Cam *cam = D_08A27468;
    char *view = cam->f50;
    if (a->f40 & 0x2000)
        return;
    float dt = a->f104 * 0.00390625f;
    if (!a->kind) {
        int use = 1;
        if (cam->f3D8 < 2) {
            D_08A28358 = 0;
            if (cam->f324 != 1 && cam->f324 != 6)
                D_08A28358 |= 2;
            else {
                if ((a->sx != 0.0f || a->sy != 0.0f || (a->pad & 2) || (a->pad & 1) || (a->pad & 4) || (a->pad & 8))) {
                    int swap = 0;
                    if (cam->f320 == 1 && cam->f324 == 6)
                        swap = 1;
                    else if (cam->f320 == 6 && cam->f324 == 1)
                        swap = 1;
                    if (swap) {
                        D_08A28358 |= 1;
                        use = 0;
                    } else
                        D_08A28358 |= 2;
                } else
                    D_08A28358 |= 2;
            }
        } else if (D_08A28358 & 1) {
            if (cam->f48 & 0x200)
                D_08A28358 |= 2;
            else if ((a->sx != 0.0f || a->sy != 0.0f || (a->pad & 2) || (a->pad & 1) || (a->pad & 4) || (a->pad & 8)))
                use = 0;
            else {
                D_08A28358 |= 2;
                D_08A28358 &= ~1;
            }
        }
        if (use)
            D_08A2835C = func_088F2E00(view);
    }
    if (a->speed != 0.0f) {
        float turn = func_08822E94(a, &moved);
        if (moved) {
            float base = sceVfpuScalarAtan2(a->world.r[2].x, a->world.r[2].z);
            if (turn * 57.29578f > a->limit)
                turn = a->limit * 0.017453292f;
            else if (turn * 57.29578f < -a->limit)
                turn = a->limit * -0.017453292f;
            float ang = Wrap(turn);
            ang += base;
            ang = Wrap(ang);
            V4 pos;
            V rot;
            Mat m;
            float x = a->world.r[3].x + a->speed * a->rate * func_08988F74(ang) * dt;
            float z = a->world.r[3].z + a->speed * a->rate * func_08988E4C(ang) * dt;
            pos.x = x;
            pos.z = z;
            pos.y = a->world.r[3].y;
            pos.w = 1.0f;
            Vfpu_Mat4Identity(&m);
            sceVfpuMatrix4RotY(&m, &m, ang);
            func_08998CAC(&m, &m, &pos);
            memcpy(&a->world, &m, 0x40);
            rot.x = 0.0f;
            rot.y = ang;
            rot.z = 0.0f;
            Actor_SetRotationVec(a, &rot);
        }
    }
    a->speed += a->accel * dt;
}
