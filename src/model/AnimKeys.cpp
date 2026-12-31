#include "game/addr.h"
#include "game/direction_keys_funcs.h"
#include "game/force_keys_funcs.h"
#include "game/mem_funcs.h"
#include "game/motion.h"
#include "game/motion_keys_funcs.h"
#include "game/offset_keys_funcs.h"
#include "game/position_keys_funcs.h"
#include "game/rotation_keys_funcs.h"
#include "game/scale_keys_funcs.h"
#include "game/shape_keys_funcs.h"
#include "game/speed_keys_funcs.h"
#include "game/texture_keys_funcs.h"
#include "game/uv_keys_funcs.h"

extern "C" {
extern int __vec_delete(Addr, int, int, int, int, int);
}

unsigned short PositionKeys_GetAttachKind(char *p)
{
    return *(unsigned short *)(p - 2);
}

int ShapeKeys_GetRotationOrder(char *p)
{
    p -= 8;
    return *(int *)p;
}

unsigned short ShapeKeys_GetShape(char *p)
{
    p -= 4;
    return *(unsigned short *)p;
}

unsigned short ShapeKeys_IsAttachRotated(char *p)
{
    p -= 2;
    return *(unsigned short *)p;
}

int DirectionKeys_GetMode(char *p)
{
    p -= 8;
    return *(int *)p;
}

unsigned short DirectionKeys_GetAttachKind(char *p)
{
    p -= 2;
    return *(unsigned short *)p;
}

unsigned short TextureKeys_GetUvOffset(char *arg0Arg)
{
    void *arg0 = (void *)arg0Arg;
    return (*(unsigned short *)((char *)arg0 + -4));
}

unsigned short TextureKeys_GetUvOffset2(char *p)
{
    return *(unsigned short *)(p - 2);
}

unsigned short UvKeys_GetWrap(char *arg0Arg)
{
    void *arg0 = (void *)arg0Arg;
    return (*(unsigned short *)((char *)arg0 + -2));
}

float ScaleKeys_GetScale(char *p)
{
    return *(float *)(p - 16);
}

float ScaleKeys_GetRandomX(void *arg0)
{
    return (*(float *)((char *)arg0 + -0xC));
}

float ScaleKeys_GetRandomY(char *p)
{
    return *(float *)(p - 8);
}

float ScaleKeys_GetRandomZ(void *arg0)
{
    return (*(float *)((char *)arg0 + -4));
}

float SpeedKeys_GetRandom(char *p)
{
    return *(float *)(p - 4);
}

extern "C" {
int func_08956138(char *p)
{
    p -= 20;
    return *(int *)p;
}
}

unsigned short RotationKeys_GetMode(char *p)
{
    p -= 16;
    return *(unsigned short *)p;
}

unsigned short RotationKeys_HasRandomScale(char *p)
{
    p -= 14;
    return *(unsigned short *)p;
}

float RotationKeys_GetRandomX(char *p)
{
    p -= 12;
    return *(float *)p;
}

float RotationKeys_GetRandomY(char *p)
{
    p -= 8;
    return *(float *)p;
}

float RotationKeys_GetRandomZ(char *p)
{
    p -= 4;
    return *(float *)p;
}

float ForceKeys_GetRandom(char *p)
{
    p -= 4;
    return *(float *)p;
}

unsigned short ForceKeys_GetKind(char *p)
{
    p -= 6;
    return *(unsigned short *)p;
}

unsigned short ForceKeys_IsAccelerating(char *p)
{
    p -= 8;
    return *(unsigned short *)p;
}

unsigned short OffsetKeys_IsScaled(char *p)
{
    return *(unsigned short *)(p - 2);
}

MotionKeys *MotionKeys_Ctor(MotionKeys *motionKeys)
{
    motionKeys->keys = 0;
    motionKeys->count = 0;
    return motionKeys;
}

void MotionKeys_Dtor(MotionKeys *motionKeys, int flags)
{
    if (!(motionKeys == 0)) {
        if (!(motionKeys->keys == 0)) {
            __vec_delete(motionKeys->keys, -1, 0x50, 0, 0x1, 0);
            motionKeys->keys = 0;
        }
        motionKeys->count = 0;
        if (!((flags & 0x1) == 0)) {
            Mem_Free(motionKeys);
        }
    }
}
