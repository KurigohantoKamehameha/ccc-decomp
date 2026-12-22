typedef struct V3 { float x, y, z; } V3;
typedef struct __attribute__((aligned(16))) M4 { float m[16]; } M4;
typedef struct Cam { char pad[0xF8]; void *skel; } Cam;
typedef struct O { char p0[0xC]; void *key; char p10[0xD4 - 0x10]; signed char d4, d5; } O;
Cam *func_08944184(void);
unsigned short func_089560EC(void *);
int func_089560E0(void *);
M4 *Vfpu_Mat4Identity(M4 *);
void func_08946F6C(V3 *, const V3 *, M4 *);
void func_0893F978(void *, M4 *);
void func_089407B4(M4 *);
void func_08998C74(M4 *, M4 *);
void func_08944084(M4 *, void *, int);
void Vfpu_Vec3Normalize(V3 *, V3 *);
float func_08946D08(void);
float func_08946C30(void);
float func_08946C70(void);
float func_08998954(const V3 *, const V3 *);
float func_089991EC(float);
void func_08998984(V3 *, const V3 *, const V3 *);
void func_08947020(M4 *, M4 *, V3 *, float);
float func_089469F0(float);
extern const V3 D_08A1F678;
extern const V3 D_08A1F684;
extern float D_08A1F750;
void func_08942560(O *o, V3 *out, M4 *m, V3 *v, V3 *a, V3 *b, float ang, float rnd)
{
    M4 t;
    Cam *c = func_08944184();
    int kind = func_089560EC(o->key);
    int mode = func_089560E0(o->key);
    Vfpu_Mat4Identity(&t);
    switch (kind) {
        case 0:
        case 11:
        case 12:
        *out = *v;
        break;
        case 6:
        if (m && (o->d5 & 6) == 4) {
            func_08946F6C(out, v, m);
        } else {
            *out = *v;
        }
        break;
        case 21:
        case 22: {
            void *sk = c->skel;
            if (sk && (o->d5 & 6) != 4) {
                M4 u;
                func_0893F978(sk, &u);
                func_08946F6C(out, v, &u);
            } else {
                *out = *v;
            }
            break;
        }
        case 17:
        case 18: {
            M4 u;
            func_089407B4(&u);
            func_08998C74(&u, &u);
            func_08946F6C(out, v, &u);
            break;
        }
        default:
        if ((unsigned int)kind >= 0x1A && (unsigned int)kind < 0x402) {
            void *sk = c->skel;
            if (sk && (o->d5 & 6) != 4) {
                M4 u;
                func_08944084(&u, sk, kind - 0x1A);
                func_08946F6C(out, v, &u);
            } else {
                *out = *v;
            }
        } else {
            out->x = 0.0f;
            out->y = 0.0f;
            out->z = 0.0f;
        }
        break;
    }
    if (mode == 0) { } else if (mode == 1) {
        out->x = b->x - a->x;
        out->y = b->y - a->y;
        out->z = b->z - a->z;
        Vfpu_Vec3Normalize(out, out);
    } else if (mode == 2) {
        out->x = a->x - b->x;
        out->y = a->y - b->y;
        out->z = a->z - b->z;
        Vfpu_Vec3Normalize(out, out);
        ;
    }
    if (ang != 0.0f || rnd != 0.0f) {
        V3 ax;
        float s = func_08946D08();
        ang = s * (ang + func_08946C30() * rnd);
        if (ang != 0.0f) {
            if (func_089991EC(func_08998954(&D_08A1F678, out)) < 0.9999f)
            func_08998984(&ax, &D_08A1F678, out);
            else
            func_08998984(&ax, &D_08A1F684, out);
            if (out->x != 0.0f || out->y != 0.0f || out->z != 0.0f) {
                func_08947020(&t, &t, out, func_08946C70() * D_08A1F750);
                func_08946F6C(&ax, &ax, &t);
                func_08947020(&t, &t, &ax, func_089469F0(ang));
                func_08946F6C(out, out, &t);
            }
        }
    }
}
