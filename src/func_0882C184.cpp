struct __attribute__((aligned(16))) V { float x, y, z; int w; V() {} V(float a, float b, float c) : x(a), y(b), z(c) {} V(const V &o) : x(o.x), y(o.y), z(o.z) {} };
extern "C" {
void Vfpu_Vec3Sub(V *, const V *, const V *);
void Vfpu_Vec3Add(V *, const V *, const V *);
void Vfpu_Vec3Scale(V *, const V *, float);
}
inline void Copy(V &o, const V &r) { o.x = r.x; o.y = r.y; o.z = r.z; }
inline V operator-(const V &a, const V &b) { V o; V r; Vfpu_Vec3Sub(&r, &a, &b); Copy(o, r); return o; }
inline V operator+(const V &a, const V &b) { V o; V r; Vfpu_Vec3Add(&r, &a, &b); Copy(o, r); return o; }
inline V operator*(const V &a, float k) { V o; V r; Vfpu_Vec3Scale(&r, &a, k); Copy(o, r); return o; }
struct Cam { char p00[0x48]; int f48; char p4C[4]; char f50[0x14]; float f64; char p68[8]; V f70, f80; char p90[0x10]; float fA0; char pA4[0x27C]; int kind; char p324[0xC]; V f330, f340; char p350[0x88]; int f3D8; char p3DC[0x104]; V f4E0, f4F0; char p500[0x58]; float f558; void *f55C; unsigned char f560, f561; char p562[0xE]; char f570[0x10]; float f580, f584;
    V At() const { return f330; } V Eye() const { return f340; } void PutAt(V *r) const { r->x = f330.x; r->y = f330.y; r->z = f330.z; } void PutEye(V *r) const { r->x = f340.x; r->y = f340.y; r->z = f340.z; }
    void SetEye(V &t, const V *v) { if (v) t = *v; f340 = t; } void SetAt(V &t, const V *v) { if (v) t = *v; f330 = t; } };
struct GS { int f0; };
extern "C" {
extern GS g_GameState;
extern Cam *D_08A27468;
void func_088312C4(Cam *); void func_0882EF60(Cam *); void func_0882E338(Cam *); void func_0882EC90(Cam *); void func_0882E420(Cam *); void func_08832138(Cam *);
void func_0882EDA0(Cam *); void func_08832AA0(Cam *); void func_0882F2A0(Cam *); void func_0882C4F0(Cam *, int); void func_08830CB4(Cam *); void func_0882E260(Cam *); void func_0882E2A8(Cam *); void func_0882E088(Cam *);
void CamAnim_Apply(void *, char *, float *, char *, float, unsigned char);
void func_0882C544(Cam *, float); void func_0882E114(Cam *, float);
void func_0882C184(Cam *o)
{
    int upd = 0;
    V t, u;V *pt = &t, *pu = &u;
    switch (o->kind) {
    case 1: case 15: if (!g_GameState.f0) func_088312C4(o); break;
    case 2: func_0882EF60(o); upd = 1; break;
    case 3: if (!g_GameState.f0) func_0882E338(o); break;
    case 4: if (g_GameState.f0) break; func_0882EC90(o); upd = 1;
    case 5: break;
    case 6: case 9: func_0882E420(o); break;
    case 7: func_08832138(o); upd = 1; break;
    case 8: if (!g_GameState.f0) func_0882EDA0(o); break;
    case 11: func_08832AA0(o); break;
    case 12: {

        if (o->f55C && !o->f560) {
            o->f558 += o->f584;
            CamAnim_Apply(o->f55C, o->f50, &o->f558, o->f570, o->f580, o->f561);
        }
        D_08A27468->SetEye(t, &o->f70);
        D_08A27468->SetAt(t, &o->f80);
        func_0882C544(D_08A27468, o->f64);
        func_0882E114(D_08A27468, o->fA0);
        break;
    }
    case 13: func_088312C4(o); break;
    case 14: func_0882F2A0(o); break;
    case 10: func_0882C4F0(o, 0); break;
    }
    if (upd) {
        Copy(u, o->f340); o->f4E0 = u;
        o->PutAt(&u); o->f4F0 = u;
    }
    func_08830CB4(o);
    func_0882E260(o);
    func_0882E2A8(o);
    func_0882E088(o);
    if (++o->f3D8 >= 4) o->f48 &= ~0x100;
}
}
