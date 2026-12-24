#include "game/pad_repeat.h"
#include "game/pad_funcs.h"
#include "game/vec3_funcs.h"
#include "game/vfpu_funcs.h"

struct __attribute__((aligned(16))) V {
    float x, y, z, w;

    V() {}

    V(float a, float b, float c, float d)
    {
        x = a;
        y = b;
        z = c;
        w = d;
    }
};

struct Ctrl {
    unsigned int time;
    unsigned int buttons;
    unsigned char lx, ly;
    unsigned char rest[6];
};

struct Pad {
    unsigned char enabled;
    int buttons;
    int masked;
    PadRepeatButton e[16];
    int f8C;
    float x, y;
    V stick;
    Ctrl cur;
    Ctrl prev;
};

extern "C" {
extern int D_089BE7A8[16];
int sceCtrlReadBufferPositive(Ctrl *, int);
}

static inline bool IsDown(Pad *p, int i)
{
    return p->e[i].state == 0 || p->e[i].state == 1;
}

static inline bool IsUp(Pad *p, int i)
{
    return p->e[i].state == 2 || p->e[i].state == 3;
}

static inline int Abs(int v)
{
    return v < 0 ? -v : v;
}

static inline float AbsF(float v)
{
    return v < 0.0f ? -v : v;
}

static inline float MaxF(float a, float b)
{
    float r = b;
    if (!(a <= b))
        r = a;
    return r;
}

static inline int Center(int v)
{
    v -= v > 128;
    return v - 127;
}

static inline float Axis(int v)
{
    if (Abs(v) < 48)
        return 0.0f;
    return (float)(v - (v < 0 ? -48 : 48)) / 79.0f;
}

static inline V operator*(const V &a, float k)
{
    V r;
    Vfpu_Vec4Scale((Vec4A *)&r, (const Vec4A *)&a, k);
    return r;
}

void Pad_Update(Pad *p)
{
    V unused, unused2;
    V *pu = &unused;
    V *pu2 = &unused2;
    p->prev = p->cur;
    sceCtrlReadBufferPositive(&p->cur, 1);
    if ((p->cur.buttons & 0x20000) || (p->cur.buttons & 0x10000)) {
        Pad_Clear((PadRepeat *)p);
        p->x = 0.0f;
        p->y = 0.0f;
        p->stick.x = 0.0f;
        p->stick.y = 0.0f;
        p->stick.z = 0.0f;
        p->stick.w = 0.0f;
        return;
    }
    if (!p->enabled)
        return;
    {
        int x = Center(p->cur.lx);
        int y = Center(p->cur.ly);
        p->x = Axis(x);
        p->y = Axis(y);
        float dead = 0.37795275f;
        float fx = (float)x / 127.0f;
        float fy = (float)-y / 127.0f;
        V dir;
        if (fx != 0.0f || fy != 0.0f) {
            V in;
            V r;
            V *out = &r;
            in.x = fx;
            in.y = 0.0f;
            in.z = fy;
            in.w = 0.0f;
            Vec3_GetNormalizedXZ(out, &in);
            dir = r;
        } else {
            dir = V(0.0f, 0.0f, 1.0f, 0.0f);
        }
        float m = MaxF(AbsF(fx), AbsF(fy));
        float k;
        if (!(dead < m))
            k = 0.0f;
        else
            k = (m - dead) / (1.0f - dead);
        p->stick = dir * k;
        unsigned int b = p->cur.buttons;
        b |= (p->y > 0.0f) << 18;
        b |= (p->x < 0.0f) << 19;
        int add = ((p->y < 0.0f) << 16) | ((p->x > 0.0f) << 17);
        b |= add;
        if (p->masked) {
            p->masked &= b;
            b &= ~p->masked;
            if (p->masked & 0xF) {
                if ((p->y < 0.0f && (p->masked & 0xC)) || (p->y > 0.0f && (p->masked & 0xE))) {
                    p->y = 0.0f;
                    p->stick.z = 0.0f;
                }
                if (p->x < 0.0f || (p->x > 0.0f && (p->masked & 0xD))) {
                    p->x = 0.0f;
                    p->stick.x = 0.0f;
                }
            }
        }
        p->buttons = b;
        for (int i = 0; i < 16; i++) {
            if (b & D_089BE7A8[i]) {
                p->e[i].state = IsDown(p, i) ? 1 : 0;
                p->e[i].time++;
            } else {
                p->e[i].state = IsUp(p, i) ? 3 : 2;
                p->e[i].time = 0;
            }
        }
    }
}
