#include "game/stl.h"
extern "C" {
struct Vec3 { float x, y, z, w; };
struct Emit { int f0; int f4; int f8; };
void func_088F2A14(Emit *);
void func_088F2AFC(Emit *, int);
void func_088F2B10(Emit *, int);
void func_088F2CA4(Emit *, Vec3 *);
}
struct Fx {
    unsigned int flags;
    int owner;
    int res;
    int pad;
    Emit emit;
    char pad1C[0x2E0 - 0x1C];
    int kind;
    void *buf;
    char pad2E8[8];
    Fx() { func_088F2A14(&emit); }
};
extern "C" {
extern char D_089BE4D8[];
extern char D_089BE4E4[];
int func_088FD814(int, const char *);
int func_088F9D5C(int);
int func_088E3594(int);
int func_088E3574(void);
void *func_088E3518(int, const char *, int);
void *Mem_NewArray(unsigned int);

Fx *func_088F9930(int owner)
{
    Vec3 up;
    up.x = 0.0f;
    up.y = 1.0f;
    up.z = 0.0f;
    int big = 0;
    Fx *fx = new Fx;
    if (!fx)
        return 0;
    fx->flags = 0;
    fx->owner = owner;
    fx->res = func_088FD814(owner, D_089BE4D8);
    fx->kind = func_088F9D5C(owner);
    if (func_088E3594(0x4000) < func_088E3574())
        big = 1;
    if (big == 1 && (fx->buf = func_088E3518(0x4000, D_089BE4E4, 0xB2)) != 0)
        fx->flags |= 2;
    else
        fx->buf = Mem_NewArray(0x4000);
    fx->emit.f4 = 0;
    fx->emit.f8 = 0;
    func_088F2AFC(&fx->emit, 0x80);
    func_088F2B10(&fx->emit, 0x40);
    func_088F2CA4(&fx->emit, &up);
    return fx;
}
}
