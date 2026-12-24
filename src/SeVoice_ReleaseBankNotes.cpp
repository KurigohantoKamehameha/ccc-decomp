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

typedef s32 M2C_UNK;

#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8 *)(expr) + (offset)))

#ifdef __cplusplus
extern "C" {
#endif
s32 sceSsNoteOff(M2C_UNK, s32, s32);
s32 func_0899B6F8(s32);
extern s32 g_SeVoices;

void SeVoice_ReleaseBankNotes(s32 arg0)
{
    s32 var_a0;
    s32 var_s2;
    s32 var_s3;
    void *temp_a0;

    var_s3 = 0;
    var_s2 = 0;
    do {
        temp_a0 = (void *)(g_SeVoices + var_s2);
        if ((M2C_FIELD(temp_a0, u8 *, 0x28) != 0) && (M2C_FIELD(temp_a0, s32 *, 8) == arg0)) {
            var_a0 = sceSsNoteOff(0, M2C_FIELD(temp_a0, s32 *, 0x10), M2C_FIELD(temp_a0, s32 *, 0x14));
            if (var_a0 == 0) {
                var_a0 = func_0899B6F8(M2C_FIELD((g_SeVoices + var_s2), s32 *, 0x18));
            }
            if (var_a0 != 0) {
                M2C_FIELD((g_SeVoices + var_s2), s8 *, 0x28) = 0;
            }
        }
        var_s3 += 1;
        var_s2 += 0x2C;
    } while (var_s3 < 0x20);
}

#ifdef __cplusplus
}
#endif
