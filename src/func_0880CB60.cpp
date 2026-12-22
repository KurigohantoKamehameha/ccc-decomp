struct V { float x, y, z; } __attribute__((aligned(16)));
struct V4 { float x, y, z, w; } __attribute__((aligned(16)));
struct Mat { V4 x, y, z, w; };
struct Model { int f0; };
struct State { int f0, f4; char p8[0x14]; int f1C; };
struct Actor { char p00[0xC]; int kind; char p10[4]; int f14; char p18[8]; int f20; char p24[0x1C]; int f40; char p44[0x3AC]; Model model; char p3F4[0x564]; int f958; char p95C[4]; int f960; char p964[0xC]; V up; char p980[0xA0]; V foot; };
extern "C" { extern State g_GameState; void *BgField_Get(void); int func_089601D4(void *); int Chara_GetKind(Actor *); int func_08805724(void); void Actor_GetPos(Actor *, V *); int Field_HasFlag(int); int func_08961A10(V *); void func_088FCF98(Model *, int, Mat *); int Flag_Get(int); void Vfpu_Mat4Identity(Mat *); int func_0880843C(void); float sceVfpuScalarAtan2(float, float); float func_08919A0C(V *); void sceVfpuMatrix4RotX(Mat *, Mat *, float); void sceVfpuMatrix4RotY(Mat *, Mat *, float); void func_08998CAC(Mat *, Mat *, V4 *); float Actor_GetYaw(Actor *); void Vfpu_Mat4Mul(Mat *, Mat *, Mat *); void func_0880BD10(Actor *, Mat *); extern char D_2002050[], D_200206E[]; }
inline float Fabs(float v) { return __builtin_allegrex_abs_s(v); }
inline bool Room(State *s) { return s->f1C != 0x9C && s->f1C != 0x9D; }
extern "C" void func_0880CB60(Actor *a, int air, bool on)
{
    bool fld = true, hit = false, chr = true;
    V pos;
    Mat bone;
    V4 p;
    Mat m, r;
    V n;
    if (!on)
        return;
    if (a->f40 & 0x10000)
        return;
    void *bg = BgField_Get();
    if (bg && func_089601D4(bg))
        return;
    if ((g_GameState.f4 & 0x40) && Chara_GetKind(a) == 2)
        return;
    if (!func_08805724() && a->kind >= 4)
        chr = false;
    Actor_GetPos(a, &pos);
    if (Field_HasFlag(0x200))
        fld = false;
    if (!func_08961A10(&pos))
        hit = Room(&g_GameState);
    for (int i = 0; i < 2; i++) {
        if (!on)
            continue;
        switch (i) {
        case 0:
            func_088FCF98(&a->model, 0x10, &bone);
            break;
        case 1:
            func_088FCF98(&a->model, 0x13, &bone);
            break;
        }
        float lim, zh;
        zh = pos.y - bone.w.y + *(float *)((char *)a + 0xA90);
        lim = 0.025f;
        zh = Fabs(zh);
        if (Flag_Get(0x62))
            lim = 0.0125f;
        else if (Flag_Get(0x7E)) {
            if (i == 0) {
                if (a->f14 == 0)
                    lim = 0.0015f;
                else
                    lim = 0.005f;
            } else {
                if (a->f14 == 0)
                    lim = 0.003f;
                else
                    lim = 0.005f;
            }
        }
        if (lim > zh) {
            if (chr && !a->f958 && (g_GameState.f4 & 0x40) && fld) {
                if (air || (a->f960 && !hit)) {
                    Vfpu_Mat4Identity(&m);
                    if (a->f960) {
                        int ok = 1;
                        int id = func_0880843C();
                        if (id == 0x2002050 || id == 0x200206E)
                            ok = 0;
                        if (!air) {
                            n.x = a->up.x;
                            n.y = a->up.y;
                            n.z = a->up.z;
                            if (!ok && (n.y >= 0.9995f && n.y <= 1.0005f))
                                n.x = n.z = 0.0f;
                            float yaw = sceVfpuScalarAtan2(n.x, n.z);
                            sceVfpuMatrix4RotX(&m, &m, func_08919A0C(&n) + 1.5707964f);
                            sceVfpuMatrix4RotY(&m, &m, yaw);
                        }
                        p.x = bone.w.x;
                        p.y = bone.w.y;
                        p.z = bone.w.z;
                        p.w = 1.0f;
                        func_08998CAC(&m, &m, &p);
                        m.w.y = a->foot.y + 0.01f;
                        if (!air && ok) {
                            Vfpu_Mat4Identity(&r);
                            sceVfpuMatrix4RotY(&r, &r, Actor_GetYaw(a));
                            Vfpu_Mat4Mul(&m, &m, &r);
                        }
                    } else {
                        m.w.x = a->foot.x;
                        m.w.y = a->foot.y;
                        m.w.z = a->foot.z;
                    }
                    if (!(a->f20 & 4))
                        func_0880BD10(a, &m);
                }
            }
        }
    next:
        ;
    }
}
