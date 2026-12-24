extern "C" {

typedef int s32;
typedef signed char s8;
extern void *g_SeVoices;

void SeVoice_Clear(void)
{
    s32 var_a1;
    void *var_a0;
    if (!var_a1) {
    }
    var_a0 = g_SeVoices;
    var_a1 = 0;
    *((s32 *)(((s8 *)var_a0) + 4)) = 0;
    do {
        *((s8 *)(((s8 *)var_a0) + 0x28)) = 0;
        *((s32 *)(((s8 *)var_a0) + 8)) = 0;
        *((s32 *)(((s8 *)var_a0) + 0xC)) = 0;
        *((s32 *)(((s8 *)var_a0) + 0x10)) = 0;
        *((s32 *)(((s8 *)var_a0) + 0x14)) = 0;
        *((s32 *)(((s8 *)var_a0) + 0x18)) = 0;
        *((s8 *)(((s8 *)var_a0) + 0x30)) = 0;
        *((s8 *)(((s8 *)var_a0) + 0x31)) = 0;
        *((s8 *)(((s8 *)var_a0) + 0x32)) = 0;
        var_a1 = var_a1 + 1;
        var_a0 = (void *)(((s8 *)var_a0) + 0x2C);
    } while (var_a1 < 0x20);
}
}
