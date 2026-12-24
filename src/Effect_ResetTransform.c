#include "game/funcs.h"
#include "game/protos.h"
typedef unsigned char undefined;
typedef unsigned char undefined1;
typedef unsigned short undefined2;
typedef unsigned int undefined3;
typedef unsigned int undefined4;
typedef unsigned long long undefined8;
typedef unsigned char byte;
typedef unsigned char uchar;
typedef unsigned short ushort;
typedef unsigned int uint;
typedef unsigned long ulong;
typedef long long longlong;
typedef unsigned long long ulonglong;
typedef unsigned char bool;
typedef int code();
typedef unsigned int size_t;
typedef unsigned short word;
typedef unsigned int dword;
typedef int int3;
typedef unsigned int uint3;
typedef long long int5;
typedef long long int6;
typedef long long int7;
typedef unsigned long long uint5;
typedef unsigned long long uint6;
typedef unsigned long long uint7;
typedef unsigned long long undefined5;
typedef unsigned long long undefined6;
typedef unsigned long long undefined7;

typedef struct S_func_08954330_p0 {
    char pad0[0xC];
    float time;
    undefined1 field_0x10;
    char pad11[0x3F];
    undefined1 field_0x50;
    char pad51[0x3F];
    unsigned short flags;
    char pad92[0x4A];
    int updateCallback;
    int drawCallback;
    int updateArg;
    int drawArg;
    char padEC[0xC];
    int skeleton;
    int fFC;
    int f100;
    float timeScale;
    undefined1 field_0x108;
    char pad109[0xB];
    undefined1 field_0x114;
    char pad115[0xB];
    undefined1 field_0x120;
    char pad121[0xF];
    float colorR;
    float colorG;
    float colorB;
    float colorA;
    unsigned char f140;
    char pad141[0x23];
    int key2;
} S_func_08954330_p0;

void *Vfpu_Vec3Set(void *, float, float, float);

void Effect_ResetTransform(S_func_08954330_p0 *p0)

{
    p0->time = 0.0;
    p0->flags = 0;
    p0->skeleton = 0;
    p0->fFC = 0;
    p0->f100 = 0;
    p0->timeScale = 1.0;
    p0->key2 = -1;
    Vfpu_Mat4Identity(&p0->field_0x10);
    Vfpu_Mat4Identity(&p0->field_0x50);
    Vfpu_Vec3Set(&p0->field_0x108, 0.0, 0.0, 0.0);
    Vfpu_Vec3Set(&p0->field_0x114, 0.0, 0.0, 0.0);
    Vfpu_Vec3Set(&p0->field_0x120, 1.0, 1.0, 1.0);
    p0->colorA = 1.0;
    p0->colorB = 1.0;
    p0->colorG = 1.0;
    p0->colorR = 1.0;
    p0->f140 = '\0';
    p0->updateCallback = 0;
    p0->drawCallback = 0;
    p0->updateArg = 0;
    p0->drawArg = 0;
    return;
}
