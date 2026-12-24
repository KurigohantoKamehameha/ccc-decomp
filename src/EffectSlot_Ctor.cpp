extern "C" {

typedef int s32;
typedef signed char s8;
typedef float f32;

void *EffectSlot_Ctor(void *arg0)
{
    s8 *new_var;
    *((s32 *)(new_var = ((s8 *)arg0) + 0)) = -1;
    *((s32 *)(((s8 *)arg0) + 4)) = 0;
    *((f32 *)(((s8 *)arg0) + 8)) = -1.0f;
    *((s32 *)(((s8 *)arg0) + 0xC)) = -1;
    return arg0;
}
}
