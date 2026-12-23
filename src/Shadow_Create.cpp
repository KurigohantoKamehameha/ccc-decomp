#include "game/funcs.h"
#include "game/stl.h"
#include "game/vec.h"

extern "C" {
struct Emit { int f0; int f4; int f8; };
void Camera_Ctor(Emit *);
void Camera_SetWidth(Emit *, int);
void Camera_SetHeight(Emit *, int);
void Camera_SetUp(Emit *, Vec4 *);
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
    Fx() { Camera_Ctor(&emit); }
};
extern "C" {
extern char D_089BE4D8[];
extern char D_089BE4E4[];
int Model_FindMesh(int, const char *);
int Shadow_BuildCopyList(int);
int Size_Align16OrFail(int);
int Edram_GetFreeSize(void);
void *Edram_New(int, const char *, int);

Fx *Shadow_Create(int owner)
{
    Vec4 up;
    up.x = 0.0f;
    up.y = 1.0f;
    up.z = 0.0f;
    int big = 0;
    Fx *fx = new Fx;
    if (!fx)
        return 0;
    fx->flags = 0;
    fx->owner = owner;
    fx->res = Model_FindMesh(owner, D_089BE4D8);
    fx->kind = Shadow_BuildCopyList(owner);
    if (Size_Align16OrFail(0x4000) < Edram_GetFreeSize())
        big = 1;
    if (big == 1 && (fx->buf = Edram_New(0x4000, D_089BE4E4, 0xB2)) != 0)
        fx->flags |= 2;
    else
        fx->buf = Mem_NewArray(0x4000);
    fx->emit.f4 = 0;
    fx->emit.f8 = 0;
    Camera_SetWidth(&fx->emit, 0x80);
    Camera_SetHeight(&fx->emit, 0x40);
    Camera_SetUp(&fx->emit, &up);
    return fx;
}
}
