extern "C" {
typedef int s32;
typedef signed char s8;
typedef float f32;
int Sound_IsStreamPlaying(void *, int);
void Sound_ApplyStreamVolume(void *, int, int);

void Sound_SetStreamVolume(s32 arg0, s32 arg1, s32 arg2, s32 arg3)
{
    void *temp_a0;
    if ((Sound_IsStreamPlaying((void *)arg0, arg1) != 0) &&
        ((temp_a0 = (void *)(arg0 + (arg1 * 0x10)), (*((s32 *)(((s8 *)temp_a0) + 0x84))) == 2))) {
        if (1) {
        }
        if (!(arg2 != 0)) {
            Sound_ApplyStreamVolume((void *)arg0, arg1, arg3);
        } else {
            *((s32 *)(((s8 *)temp_a0) + 0x84)) = 3;
            *((f32 *)(((s8 *)temp_a0) + 0x88)) = 0.0f;
            *((f32 *)(((s8 *)temp_a0) + 0x8C)) = (f32)(1.0f / ((f32)arg2));
            *((s32 *)(((s8 *)temp_a0) + 0x90)) = (s32)(((f32)arg3) * 0.25f);
        }
    }
}
}
