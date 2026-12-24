typedef int s32;
typedef unsigned int u32;
typedef short s16;
typedef unsigned short u16;
typedef signed char s8;
typedef unsigned char u8;
typedef float f32;
typedef double f64;
typedef long long s64;
typedef unsigned long long u64;

#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8 *)(expr) + (offset)))

#ifdef __cplusplus
extern "C" {
#endif
void Sound_StopVoice(int, int, int);
int Sound_IsVoicePlaying(void *, int);

void Sound_StopVoiceById(s32 arg0, s32 arg1, s32 arg2)
{
    if (Sound_IsVoicePlaying((void *)arg0, arg1) != 0) {
        Sound_StopVoice(arg0, M2C_FIELD((arg0 + (arg1 * 4)), s32 *, 0x468), arg2);
    }
}

#ifdef __cplusplus
}
#endif
